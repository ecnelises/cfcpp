/* cf-test
purpose = "Use a conversion facet in both directions on a binary file."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "filebuf.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <cstdio>
#include <fstream>
#include <locale>
#include <string>
int main() {
  constexpr auto mode = static_cast<std::codecvt_mode>(
      std::little_endian | std::consume_header | std::generate_header);
  std::locale loc(std::locale::classic(),
                  new std::codecvt_utf16<wchar_t, 0x10ffff, mode>);
  {
    std::wofstream s;
    s.imbue(loc);
    s.open("utf16.dat", std::ios::binary);
    s << L"A\u03a9!";
    s.close();
    if (!s)
      return 1;
  }
  {
    std::ifstream f("utf16.dat", std::ios::binary);
    char data[8];
    f.read(data, 8);
    if (f.gcount() != 8 ||
        std::string(data, 8) != std::string("\xff\xfe\x41\0\xa9\x03!\0", 8))
      return 2;
  }
  std::wifstream f;
  f.imbue(loc);
  f.open("utf16.dat", std::ios::binary);
  std::wstring s;
  std::getline(f, s);
  if (s != L"A\u03a9!" || f.bad())
    return 3;
  f.close();
  return std::remove("utf16.dat") ? 4 : 42;
}
