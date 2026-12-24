/* cf-test
purpose = "Reject an invalid internal character and malformed external bytes."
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
  std::stringbuf input("\xed\xa0\x80");
  std::wbuffer_convert<std::codecvt_utf8<wchar_t>> cv(&input);
  if (cv.sgetc() != std::char_traits<wchar_t>::eof())
    return 1;
  return cv.sputc(wchar_t(0xd800)) == std::char_traits<wchar_t>::eof() ? 42 : 2;
}
