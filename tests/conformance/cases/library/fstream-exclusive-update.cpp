/* cf-test
purpose = "Create an exclusive binary update file and reject reopening it in the same mode."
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
  using O = std::ios;
  std::fstream f("f", O::in | O::out | O::trunc | O::binary | O::noreplace);
  if (!f)
    return 1;
  f.put('*');
  f.seekg(0, std::ios::beg);
  if (f.get() != '*')
    return 2;
  f.close();
  f.open("f", O::in | O::out | O::trunc | O::binary | O::noreplace);
  return f.fail() && !f.is_open() ? 42 : 3;
}
