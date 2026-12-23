/* cf-test
purpose = "Fail a second exclusive open without truncating existing data."
clauses = ["filebuf.members"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_ios_noreplace = 202207}
*/
#include <fstream>
#include <cstdio>
#include <string>
#include <utility>
int main() {
  using I = std::ios;
  {
    std::ofstream a("exclusive", I::noreplace);
    if (!a)
      return 1;
    a << '*';
  }
  std::ofstream b("exclusive", I::binary | I::noreplace);
  if (!b.fail() || b.is_open())
    return 2;
  std::ifstream a("exclusive");
  return a.get();
}
