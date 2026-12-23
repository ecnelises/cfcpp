/* cf-test
purpose = "Convert wide characters for formatted output and input through a file."
clauses = ["filebuf.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  {
    std::wofstream s("w");
    s << L"42!";
  }
  std::wifstream s("w");
  int n = 0;
  s >> n;
  return s.get() == L'!' ? n : 1;
}
