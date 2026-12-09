/* Where the startup log and diagnostics go, with and without RecompLauncher.
 * Build: c++ -std=c++17 -Isrc/mods tests/test_mmx5_diagnostic_paths.cpp */
#include "mmx5_diagnostic_paths.h"
#include <cstdio>
#include <cstdlib>
#define CHECK(x) do {if(!(x)) {fprintf(stderr,"line %d: %s\n",__LINE__,#x);return 1;}} while(0)
static void set(const char *name,const char *value) {
#ifdef _WIN32
    _putenv_s(name,value?value:"");
#else
    if(value)setenv(name,value,1);else unsetenv(name);
#endif
}
int main(int,char **argv) {
    namespace fs=std::filesystem;
#ifdef _WIN32
    const fs::path data="C:/mmx5-launcher-data",other="C:/mmx5-other";
#else
    const fs::path data="/tmp/mmx5-launcher-data",other="/tmp/mmx5-other";
#endif
    set("RECOMPLAUNCHER_DATA",nullptr);
    auto program=fs::canonical(fs::u8path(argv[0])).parent_path();
    // Without the launcher nothing changes.
    CHECK(mmx5_diagnostic_launcher_data().empty());
    CHECK(mmx5_diagnostic_application_directory()==program);
    CHECK(mmx5_diagnostic_directory(program)==program/"saves"/"diagnostics");
    CHECK(mmx5_diagnostic_directory(other)==other/"saves"/"diagnostics");
    // A relative value is ignored.
    set("RECOMPLAUNCHER_DATA","relative/data");
    CHECK(mmx5_diagnostic_launcher_data().empty());
    CHECK(mmx5_diagnostic_application_directory()==program);
    CHECK(mmx5_diagnostic_directory(program)==program/"saves"/"diagnostics");
    // Under the launcher the logs sit beside saves, never inside.
    set("RECOMPLAUNCHER_DATA",data.u8string().c_str());
    CHECK(mmx5_diagnostic_launcher_data()==data);
    CHECK(mmx5_diagnostic_application_directory()==data);
    CHECK(mmx5_diagnostic_directory(mmx5_diagnostic_application_directory())==data/"diagnostics");
    CHECK(mmx5_diagnostic_directory(other)==other/"saves"/"diagnostics");
    set("RECOMPLAUNCHER_DATA",nullptr);
    puts("diagnostic paths ok");
    return 0;
}
