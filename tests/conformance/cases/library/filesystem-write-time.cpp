/* cf-test
purpose = "Convert timestamps across the epoch at the resolution of the target."
clauses = ["fs.op.last.write.time"]
mode = "run"
result = 42
hosted = true
*/
#include <filesystem>
#include <fstream>
namespace fs = std::filesystem;
using P = fs::path;

int main() {
  {
    std::ofstream f("clock");
  }
  for (long long ns :
       {-123456789LL, -1LL, 0LL, 1LL, 123456789LL, 1690345612345678901LL}) {
    auto time = fs::file_time_type(std::chrono::nanoseconds(ns));
    fs::last_write_time("clock", time);
#ifdef _WIN32
    time = fs::file_time_type(
        std::chrono::nanoseconds(ns - ((ns % 100 + 100) % 100)));
#endif
    if (fs::last_write_time("clock") != time)
      return 1;
  }
  return fs::remove("clock") ? 42 : 2;
}
