/* cf-test
purpose = "Destroy the supplied code conversion facet exactly once."
clauses = ["depr.codecvt.syn", "depr.locale.stdcvt.req", "locale.codecvt.virtuals", "depr.conversions.string"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <codecvt>
#include <locale>
#include <type_traits>
int live;
struct Converter : std::codecvt_utf8<wchar_t> {
  Converter() { ++live; }
  ~Converter() { --live; }
};
int main() {
  using C = std::wstring_convert<Converter>;
  static_assert(!std::is_copy_constructible_v<C>);
  static_assert(!std::is_copy_assignable_v<C>);
  {
    C conv(new Converter);
    if (live != 1 || conv.to_bytes(L"42") != "42")
      return 1;
    std::wbuffer_convert<Converter> buffer(nullptr, new Converter);
    if (live != 2)
      return 2;
  }
  return live ? 3 : 42;
}
