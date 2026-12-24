/* cf-test
purpose = "Retain a surrogate pair across separate stream buffer writes and reads."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "depr.conversions.buffer"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <locale>
#include <sstream>
int main() {
  using Buffer =
      std::wbuffer_convert<std::codecvt_utf8_utf16<char16_t>, char16_t>;
  using T = std::char_traits<char16_t>;
  Buffer b;
  if (b.rdbuf() || b.sgetc() != T::eof() || b.sputc(u'A') != T::eof())
    return 1;
  std::stringbuf s;
  if (b.rdbuf(&s) || b.rdbuf() != &s)
    return 2;
  if (b.sputc(0xd83c) == T::eof() || !s.str().empty())
    return 3;
  if (b.sputc(0xdf0f) == T::eof() || b.pubsync() ||
      s.str() != "\xf0\x9f\x8c\x8f")
    return 4;
  if (b.sbumpc() != 0xd83c || b.sbumpc() != 0xdf0f || b.sgetc() != T::eof())
    return 5;
  return b.rdbuf(nullptr) == &s ? 42 : 6;
}
