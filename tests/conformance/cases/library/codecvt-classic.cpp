/* cf-test
purpose = "Provide the required byte, wide and Unicode facets in the classic locale."
clauses = ["locale.category","depr.locale.category"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
#include <string>
using State = std::mbstate_t;
using CV = std::codecvt_base;
using Bytes = std::codecvt<char, char, State>;
using Wide = std::codecvt<wchar_t, char, State>;
using UTF16 = std::codecvt<char16_t, char8_t, State>;
using UTF32 = std::codecvt<char32_t, char8_t, State>;
int main() {
  auto l = std::locale::classic();
  return std::has_facet<Bytes>(l) && std::has_facet<Wide>(l) &&
                 std::has_facet<UTF16>(l) && std::has_facet<UTF32>(l)
             ? 42
             : 0;
}
