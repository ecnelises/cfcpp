/* cf-test
purpose = "Preserve embedded nulls, pairs and counts across many buffer boundaries."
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
  std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> converter;
  std::u16string text(129, u'!');
  text[1] = 0;
  text[127] = 0xd83c;
  text[128] = 0xdf0f;
  auto bytes = converter.to_bytes(text.data(), text.data() + text.size());
  if (converter.converted() != 129 || bytes.size() != 131 || bytes[1])
    return 1;
  if (converter.from_bytes(bytes) != text || converter.converted() != 131)
    return 2;
  return converter.from_bytes('x') == u"x" && converter.converted() == 1 ? 42
                                                                         : 3;
}
