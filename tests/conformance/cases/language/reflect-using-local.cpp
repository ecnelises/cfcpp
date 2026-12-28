/* cf-test
purpose = "Reflect a local type alias that hides an outer using-declaration."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
using T = long;
}
using lib::T;
int main() {
  using T = int;
  static_assert(dealias(^^T) == ^^int);
  return T(42);
}
