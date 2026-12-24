/* cf-test
purpose = "Use caller-provided replacement strings for input and output errors."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "depr.conversions.string"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <locale>
int main() {
  using F = std::codecvt_utf8<char32_t, 127>;
  std::wstring_convert<F, char32_t> c("bad", U"invalid");
  if (c.to_bytes(U'!') != "!" || c.to_bytes(U'\u03a9') != "bad")
    return 1;
  return c.from_bytes("ok\xc3\xa9") == U"invalid" && c.converted() == 2 ? 42
                                                                        : 2;
}
