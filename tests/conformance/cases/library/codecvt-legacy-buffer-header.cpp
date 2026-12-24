/* cf-test
purpose = "Consume an initial header and allow putback of the first wide character."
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
  using F = std::codecvt_utf8<wchar_t, 0x10ffff, std::consume_header>;
  std::stringbuf data("\xef\xbb\xbf\xe6\x97\xa5!");
  std::wbuffer_convert<F> buf(&data);
  if (buf.sgetc() != L'\u65e5' || buf.sbumpc() != L'\u65e5')
    return 1;
  if (buf.sungetc() != L'\u65e5' || buf.snextc() != L'!')
    return 2;
  return buf.sbumpc() == L'!' ? 42 : 3;
}
