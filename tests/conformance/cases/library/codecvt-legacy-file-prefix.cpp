/* cf-test
purpose = "Move an unfinished UTF-16 output sequence after its header, then reject a truncated sequence on close."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals", "depr.locale.stdcvt.req", "filebuf.members"]
years = [20, 23]
hosted = true
mode = "run"
result = 42
*/
#include <codecvt>
#include <fstream>
#include <locale>
#include <utility>
int main() {
  using Cv = std::codecvt_utf8_utf16<wchar_t, 0x10ffff, std::generate_header>;
  using T = std::char_traits<wchar_t>;
  std::wfilebuf b;
  b.pubimbue(std::locale(std::locale::classic(), new Cv));
  if (!b.open("test", std::ios::out | std::ios::binary))
    return 1;
  if (T::eq_int_type(b.sputc(wchar_t(0xd83d)), T::eof()))
    return 2;
  std::wfilebuf moved(std::move(b));
  if (b.is_open() || !moved.is_open())
    return 3;
  if (T::eq_int_type(moved.sputc(wchar_t(0xde00)), T::eof()) || !moved.close())
    return 4;
  std::ifstream s("test", std::ios::binary);
  if (s.get() != 0xef || s.get() != 0xbb || s.get() != 0xbf)
    return 5;
  if (s.get() != 0xf0 || s.get() != 0x9f || s.get() != 0x98 ||
      s.get() != 0x80 || s.get() != -1)
    return 6;
  if (!moved.open("incomplete", std::ios::out | std::ios::binary))
    return 7;
  if (T::eq_int_type(moved.sputc(wchar_t(0xd83d)), T::eof()))
    return 8;
  if (moved.close() || moved.is_open())
    return 9;
  return 42;
}
