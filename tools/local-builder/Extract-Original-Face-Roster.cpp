// Recover original Blerc vertex indices from local OpenGOAL FR3 pose data.
// The mod remap is not serialized. Recover it by matching original ordered
// strips/materials against their exact split mod strips and shared vertices.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <map>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

namespace {
using Strip = std::vector<u32>;
constexpr u32 NONE = UINT32_MAX;
std::vector<Strip> split(const std::vector<u32>& indices, const tfrag3::MercDraw& d) {
  std::vector<Strip> result;
  Strip current;
  for (size_t k = d.first_index; k < d.first_index + (size_t)d.index_count; ++k) {
    u32 i = indices.at(k);
    if (i == NONE) {
      if (!current.empty()) result.push_back(std::move(current));
      current.clear();
    } else {
      current.push_back(i);
    }
  }
  if (!current.empty()) result.push_back(std::move(current));
  return result;
}
bool equals(const Strip& lhs, const Strip& rhs,
            const std::vector<tfrag3::MercVertex>& global, const std::vector<tfrag3::MercVertex>& local,
            const std::vector<u32>& mapping) {
  if (lhs.size() != rhs.size()) return false;
  for(size_t i=0;i<lhs.size();++i) {
    const u32 mod=rhs[i], main=lhs[i];
    if(mapping.at(mod)!=NONE && mapping.at(mod)!=main) return false;
    const auto& a=global.at(main);const auto& b=local.at(mod);
    if (memcmp(a.pos,b.pos,12)||memcmp(a.normal,b.normal,12)||memcmp(a.weights,b.weights,12)||
        memcmp(a.st,b.st,8)||memcmp(a.rgba,b.rgba,4)||memcmp(a.mats,b.mats,3))return false;
  }
  return true;
}
bool same_draw(const tfrag3::MercDraw& a, const tfrag3::MercDraw& b) {
  return a.tree_tex_id==b.tree_tex_id && a.eye_id==b.eye_id &&
         a.mode.get_clamp_s_enable()==b.mode.get_clamp_s_enable() &&
         a.mode.get_clamp_t_enable()==b.mode.get_clamp_t_enable();
}
}
int main(int argc,char** argv) {
  if(argc!=4)return 2;
  auto zip=file_util::read_binary_file(std::string(argv[1]));
  auto bytes=compression::decompress_zstd(zip.data(),zip.size());
  tfrag3::Level level; Serializer ser(bytes.data(),bytes.size());level.serialize(ser);
  const auto& m=level.merc_data;
  auto model=std::find_if(m.models.begin(),m.models.end(),[&](const auto& x){return x.name==argv[2];});
  if(model==m.models.end())return 2;
  std::set<u32> globally_morphed;
  for(const auto& e:model->effects) {
    if(e.mod.blerc.int_data.empty())continue;
    std::vector<u32> mapping(e.mod.vertices.size(),NONE);
    size_t lo=0;
    for(const auto& d:e.mod.mod_draw) {
      auto modified_strips=split(m.indices,d);
      bool found=false;
      for(size_t i=lo;i<e.all_draws.size();++i) {
        const auto& candidate=e.all_draws[i];
        if(!same_draw(candidate,d))continue;
        auto trial=mapping;
        const auto original=split(m.indices,candidate);
        size_t p=0;
        bool matched=true;
        for(const auto& s:modified_strips) {
          while(p<original.size()&&!equals(original[p],s,m.vertices,e.mod.vertices,trial))p++;
          if(p==original.size()){matched=false;break;}
          for(size_t k=0;k<s.size();++k) trial[s[k]]=original[p][k];
          ++p;
        }
        if(matched) {
          lo=i+1;
          mapping=std::move(trial);
          found=true;break;
        }
      }
      if(!found){fputs("cannot map a mod strip to its original vertices\n",stderr);return 2;}
    }
    const auto& b=e.mod.blerc.int_data;
    size_t p=0;
    while(p<b.size()) {
      while(p<b.size()&&b[p]!=NONE)++p;
      if(p+1>=b.size())return 2;
      u32 original=mapping.at(b[p+1]);
      if(original==NONE)return 2;
      globally_morphed.insert(original);
      p+=2;
    }
  }
  if(globally_morphed.empty())return 2;
  FILE* f=fopen(argv[3],"wbx");
  if(!f)return 2;
  for(u32 id:globally_morphed) fprintf(f,"%u\n",id);
  return fclose(f)!=0;
}
