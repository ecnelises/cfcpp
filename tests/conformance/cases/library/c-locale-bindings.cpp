/* cf-test
purpose = "The locale wrapper and the C header expose the same localeconv function and type"
clauses = ["headers", "c.locales"]
mode = "run"
result = 42
hosted = true
profile = "global-c-names"
*/
#include <clocale>
::lconv* query() { return localeconv(); }
#include <locale.h>
int main(){
  std::lconv *p = query();
  return p->decimal_point[0] == '.' && &::localeconv == &std::localeconv ? 42 : 1;
}
