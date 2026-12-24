/* cf-test
purpose = "Return failure when the underlying stream cannot hold a multibyte sequence."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "depr.conversions.buffer"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <locale>
#include <streambuf>
struct Sink : std::streambuf {
  char data[2]{};
  Sink() { setp(data, data + 2); }
};
int main() {
  Sink out;
  std::wbuffer_convert<std::codecvt_utf8<wchar_t>> cv(&out);
  if (cv.sputc(L'\u20ac') != std::char_traits<wchar_t>::eof())
    return 1;
  return cv.pubsync() == -1 &&
                 static_cast<unsigned char>(out.data[0]) == 0xe2 &&
                 static_cast<unsigned char>(out.data[1]) == 0x82
             ? 42
             : 2;
}
