/* cf-test
purpose = "Use character convenience functions on narrow and wide code units."
clauses = ["locale.convenience"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
int main() {
  std::locale loc;
  return std::isalpha('a', loc) && std::toupper(L'z', loc) == L'Z' &&
                 std::use_facet<std::numpunct<char>>(loc).truename() == "true"
             ? 42
             : 1;
}
