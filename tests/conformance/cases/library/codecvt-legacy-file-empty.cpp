/* cf-test
purpose = "Handle a byte order mark followed by end of file without reporting bad input."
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
int main() {
  {
    std::ofstream s("bom.dat", std::ios::binary);
    s.write("\xef\xbb\xbf", 3);
  }
  std::wifstream in;
  in.imbue(std::locale(
      std::locale::classic(),
      new std::codecvt_utf8<wchar_t, 0x10ffff, std::consume_header>));
  in.open("bom.dat", std::ios::binary);
  if (!in)
    return 1;
  auto c = in.get();
  if (in.bad())
    return 2;
  if (!in.eof() || c != std::char_traits<wchar_t>::eof())
    return 3;
  in.close();
  return std::remove("bom.dat") ? 4 : 42;
}
