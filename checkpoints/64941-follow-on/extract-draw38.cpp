#include <algorithm>
#include <array>
#include <cstdio>
#include <set>
#include <unordered_map>
#include <vector>
#include <string>
#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"
struct V { float x,y,z,s,t; uint8_t c[8][3]; };
static_assert(sizeof(V)==44);
int main(int n,char** a){
 if(n!=3)return 2;
 auto bytes=file_util::read_binary_file(std::string(a[1]));
 auto data=compression::decompress_zstd(bytes.data(),bytes.size());
 tfrag3::Level G;Serializer ser(data.data(),data.size());G.serialize(ser);
 if(G.level_name!="beach")return 3;
 auto& t=G.tfrag_trees[0].at(0);t.unpack();
 auto& d=t.draws.at(38);
 const auto& tex=G.textures.at(56);
 if(d.tree_tex_id!=56||tex.combo_id!=13893688||tex.w!=128||tex.h!=128||
    !d.mode.get_depth_write_enable()||d.mode.get_aref()!=38||!t.use_strips)return 4;
 const std::set<unsigned> groups={183,277,282,283,287,289,291,292,293,294,296};
 std::set<unsigned> used;
 std::vector<V> v;std::vector<u16> ix;std::unordered_map<u32,u16> map;
 auto conv=[&](u32 i){const auto& p=t.unpacked.vertices.at(i); V q{};
    q.x=p.x/4096.f;q.y=p.y/4096.f;q.z=p.z/4096.f;q.s=p.s;q.t=p.t;
    for(unsigned k=0;k<8;++k)for(unsigned ch=0;ch<3;++ch)q.c[k][ch]=t.colors.read(p.color_index,k,ch);
    return q;};
 auto append=[&](u32 i){auto [it,added]=map.emplace(i,v.size());if(added)v.push_back(conv(i));ix.push_back(it->second);};
 unsigned off=d.unpacked.idx_of_first_idx_in_full_buffer;
 std::vector<u32> all_ids;
 for(auto& g:d.vis_groups){
   unsigned a=0,b=0,i=0;
   const bool keep=groups.count(g.vis_idx_in_pc_bvh);
   if(keep)used.insert(g.vis_idx_in_pc_bvh);
   for(unsigned j=off;j<off+g.num_inds;++j){
     const u32 c=t.unpacked.indices.at(j);
     if(c==UINT32_MAX){i=0;continue;}
     all_ids.push_back(c);
     if(keep&&i>=2&&a!=b&&b!=c&&a!=c){
       if(i&1){append(b);append(a);}else{append(a);append(b);}append(c);
     }
     a=b;b=c;++i;
   }
   off+=g.num_inds;
 }
 std::sort(all_ids.begin(),all_ids.end());all_ids.erase(std::unique(all_ids.begin(),all_ids.end()),all_ids.end());
 if(used!=groups||v.size()>=65536||ix.empty())return 5;
 FILE* f=fopen(a[2],"wb");if(!f)return 6;
 const u32 h[]={static_cast<u32>(v.size()),static_cast<u32>(ix.size()),static_cast<u32>(all_ids.size()),
     (d.mode.get_clamp_s_enable()?0x10000u:0u)|(d.mode.get_clamp_t_enable()?0x20000u:0u)|0x2605u};
 fwrite(h,4,4,f);fwrite(v.data(),sizeof(V),v.size(),f);fwrite(ix.data(),2,ix.size(),f);
 for(auto i:all_ids){const auto o=conv(i);fwrite(&o,sizeof(V),1,f);}
 fwrite(tex.data.data(),4,tex.data.size(),f);fclose(f);
 printf("kept %zu verts %zu triangles, %zu exact vis groups, draw flags %x, all source verts %zu\n",v.size(),ix.size()/3,used.size(),h[3],all_ids.size());
}
