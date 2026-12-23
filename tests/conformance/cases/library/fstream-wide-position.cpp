/* cf-test
purpose = "Restore an external UTF-8 byte offset saved after consuming a multibyte character."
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
    std::wofstream s("raw", std::ios::binary);
    s << L"海*";
  }
  std::wifstream s("raw", std::ios::binary);
  if (s.peek() != L'海' || s.tellg() != std::wstreampos(0))
    return 1;
  s.get();
  auto p = s.tellg();
  if (p != std::wstreampos(3))
    return 2;
  s.seekg(0, std::ios::beg);
  if (s.get() != L'海')
    return 3;
  s.seekg(p);
  return s.get();
}
