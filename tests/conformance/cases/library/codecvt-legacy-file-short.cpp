/* cf-test
purpose = "Report an incomplete code unit after a complete byte order mark."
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
    std::ofstream s("short-bom.dat", std::ios::binary);
    s.write("\xff\xfe\x41", 3);
  }
  std::wifstream in;
  in.imbue(std::locale(
      std::locale::classic(),
      new std::codecvt_utf16<wchar_t, 0x10ffff, std::consume_header>));
  in.open("short-bom.dat", std::ios::binary);
  if (!in)
    return 1;
  auto c = in.get();
  if (!in.bad() || c != std::char_traits<wchar_t>::eof())
    return 2;
  in.close();
  return std::remove("short-bom.dat") ? 3 : 42;
}
