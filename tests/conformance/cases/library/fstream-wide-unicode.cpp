/* cf-test
purpose = "Check the UTF-8 bytes emitted by a wide file and decode them again."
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
    s << L"é海🌻!";
    if (!s)
      return 1;
  }
  std::ifstream raw("raw", std::ios::binary);
  std::string b;
  std::getline(raw, b);
  if (b != "é海🌻!")
    return 2;
  raw.close();
  std::wifstream s("raw", std::ios::binary);
  std::wstring v;
  std::getline(s, v);
  return v == L"é海🌻!" ? 42 : 3;
}
