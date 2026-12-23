/* cf-test
purpose = "Dispatch a derived wide facet through its inherited identifier."
clauses = ["locale.ctype.virtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
struct widen : std::ctype<wchar_t> {
  wchar_t do_widen(char c) const override {
    return c == '#' ? L'!' : std::ctype<wchar_t>::do_widen(c);
  }
};
int main() {
  std::locale l(std::locale::classic(), new widen);
  return std::use_facet<std::ctype<wchar_t>>(l).widen('#') == L'!' ? 42 : 0;
}
