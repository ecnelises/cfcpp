/* cf-test
purpose = "A supplied conversion state persists while ordinary conversions start afresh."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "depr.conversions.string"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <locale>
int main() {
  using F = std::codecvt_utf8<wchar_t, 0x10ffff, std::generate_header>;
  std::wstring_convert<F> c(new F, std::mbstate_t{});
  if (c.to_bytes(L'!') != "\xef\xbb\xbf!" || c.to_bytes(L'?') != "?")
    return 1;
  std::wstring_convert<F> fresh;
  if (fresh.to_bytes(L'!') != "\xef\xbb\xbf!" ||
      fresh.to_bytes(L'?') != "\xef\xbb\xbf?")
    return 2;
  return 42;
}
