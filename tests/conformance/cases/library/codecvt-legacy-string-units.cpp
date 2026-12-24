/* cf-test
purpose = "Count consumed input elements for both directions and preserve the valid prefix on error."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "depr.conversions.string"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <locale>
#include <string>
int main() {
  std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> conv;
  std::u16string text = u"\u03a9\U0001f30fA";
  auto b = conv.to_bytes(text);
  if (conv.converted() != 4 || b != "\xce\xa9\xf0\x9f\x8c\x8f"
                                    "A")
    return 1;
  auto s = conv.from_bytes(b);
  if (conv.converted() != 7 || s != text)
    return 2;
  try {
    conv.from_bytes("a\xff");
    return 3;
  } catch (const std::range_error &) {
  }
  return conv.converted() == 1 ? 42 : 4;
}
