/* cf-test
purpose = "Different facet types have distinct identifiers."
clauses = ["locale.id","locale.category"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  return &std::ctype<char>::id != &std::ctype<wchar_t>::id &&
                 &std::ctype<char>::id != &std::numpunct<char>::id
             ? 42
             : 1;
}
