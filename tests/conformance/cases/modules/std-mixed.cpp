/* cf-test
purpose = "A textual header inclusion and standard module import share the same type identity"
clauses = ["std.modules","module.import"]
mode = "run"
result = 42
years = [23,26]
hosted = true
reference_requires = {"__cpp_lib_modules" = 202207}
*/
#include <array>
using Pair = std::array<int, 2>;
import std;
static_assert(std::is_same_v<Pair, std::array<int, 2>>);
int main() {
  Pair p{20, 22};
  return p[0] + p[1];
}
