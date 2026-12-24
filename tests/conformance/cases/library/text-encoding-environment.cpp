/* cf-test
purpose = "Preserve the environment encoding when the program changes its C locale."
clauses = ["text.encoding.members", "clocale.syn"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <clocale>
#include <text_encoding>
using E = std::text_encoding;
int main() {
  auto env = E::environment();
  std::setlocale(LC_ALL, "C.UTF-8");
  if (env != E::environment())
    return 1;
  if (E::environment_is<E::UTF8>() != (env == E::UTF8))
    return 2;
  std::setlocale(LC_ALL, "C");
  return E::environment() == env &&
                 E::environment_is<E::id::ASCII>() == (env == E::ASCII)
             ? 42
             : 3;
}
