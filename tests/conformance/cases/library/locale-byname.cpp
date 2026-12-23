/* cf-test
purpose = "Install the C locale by name from both a pointer and a string."
clauses = ["locale.ctype.byname","locale.numpunct.byname"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  std::locale a(std::locale(), new std::ctype_byname<char>("C"));
  std::locale b(a, new std::numpunct_byname<wchar_t>(std::string("C")));
  return std::isalpha('x', b) &&
                 std::use_facet<std::numpunct<wchar_t>>(b).decimal_point() ==
                     L'.'
             ? 42
             : 0;
}
