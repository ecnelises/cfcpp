/* cf-test
purpose = "Read back formatted wide output through the same underlying byte buffer."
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
  std::stringbuf bytes;
  std::wbuffer_convert<std::codecvt_utf8<wchar_t>> buf(&bytes);
  std::wiostream io(&buf);
  io << L"\u03a9 42!";
  io.flush();
  if (!io || bytes.str() != "\xce\xa9 42!")
    return 1;
  wchar_t c = 0;
  int n = 0;
  io >> c >> n;
  if (c != L'\u03a9' || io.peek() != L'!' || io.get() != L'!')
    return 2;
  return n;
}
