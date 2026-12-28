/* cf-test
purpose = "Retain an accepted UTF-16 prefix after a malformed continuation and reject invalid UTF-32 scalars."
clauses = ["filebuf.virtuals", "locale.codecvt.virtuals"]
hosted = true
profile = "wide-utf8"
mode = "run"
result = 42
*/
#include <fstream>
int main() {
  std::wfilebuf b;
  b.pubsetbuf(nullptr, 0);
  if (!b.open("test", std::ios::out | std::ios::binary))
    return 1;
  using T = std::char_traits<wchar_t>;
  if constexpr (sizeof(wchar_t) == 2) {
    if (T::eq_int_type(b.sputc(wchar_t(0xd83d)), T::eof()))
      return 2;
    if (!T::eq_int_type(b.sputc(L'!'), T::eof()))
      return 3;
    if (b.pubseekoff(0, std::ios::cur) != std::wstreampos(-1))
      return 4;
    if (T::eq_int_type(b.sputc(wchar_t(0xde00)), T::eof()))
      return 5;
  } else {
    if (!T::eq_int_type(b.sputc(wchar_t(0xd83d)), T::eof()))
      return 6;
    if (T::eq_int_type(b.sputc(wchar_t(0x1f600)), T::eof()))
      return 7;
  }
  if (!b.close())
    return 8;
  std::ifstream s("test", std::ios::binary);
  if (s.get() != 0xf0 || s.get() != 0x9f || s.get() != 0x98 ||
      s.get() != 0x80 || s.get() != -1)
    return 9;
  return 42;
}
