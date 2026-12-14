#include <string>
#include <optional>
#include "decompiler/config.h"
#include "decompiler/decompilation_process.h"
#include "common/util/FileUtil.h"
#include "common/log/log.h"
int main(int argc,char** argv){
 if(argc!=6)return 2;
 fs::path proj(argv[1]);fs::path config(argv[2]);fs::path disc(argv[3]);fs::path out(argv[4]);
 if(!file_util::setup_project_path(proj))return 2;
 lg::set_file("legacy-lod-verify");
 lg::set_file_level(lg::level::info);
 lg::set_stdout_level(lg::level::info);
 lg::set_flush_level(lg::level::info);
 lg::initialize();
 lg::disable_ansi_colors();
 const auto c=decompiler::read_config_file(config,"ntsc_v1",argv[5]);
 file_util::create_dir_if_needed(out);
 file_util::create_dir_if_needed(out/"assets");
 return run_decompilation_process(c,disc,out,false);
}
