/* cf-test
purpose = "Propagate named C++ locale categories to the C locale."
clauses = ["clocale.syn", "locale.statics", "locale.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <clocale>
#include <cstdlib>
#include <locale>
int main() {
  std::locale u("C.UTF-8");
  auto l = std::locale(std::locale::classic(), u, std::locale::ctype);
  auto old = std::locale::global(l);
  int n = MB_CUR_MAX == 4 && l == std::locale() && u != l &&
                  old.name() == "C" &&
                  l.name() == std::setlocale(LC_ALL, nullptr)
              ? 42
              : 1;
  std::locale::global(old);
  return MB_CUR_MAX == 1 ? n : 2;
}
