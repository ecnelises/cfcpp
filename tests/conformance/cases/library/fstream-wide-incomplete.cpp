/* cf-test
purpose = "Report a partial final UTF-8 sequence while extracting from a wide file."
clauses = ["filebuf.virtuals"]
mode = "run"
result = 42
hosted = true
profile = "wide-utf8"
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  {
    std::ofstream s("raw", std::ios::binary);
    s.write("\xc2", 1);
  }
  std::wifstream s("raw", std::ios::binary);
  s.get();
  return s.bad() ? 42 : 1;
}
