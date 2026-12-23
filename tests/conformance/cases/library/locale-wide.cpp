/* cf-test
purpose = "Check classification and conversion for the classic wide facet."
clauses = ["locale.ctype.members"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  const std::ctype<wchar_t> &f =
      std::use_facet<std::ctype<wchar_t>>(std::locale());
  return f.is(std::ctype_base::xdigit, L'F') && f.toupper(L'y') == L'Y' &&
                 f.widen('x') == L'x' && f.narrow(L'Z', '?') == 'Z'
             ? 42
             : 1;
}
