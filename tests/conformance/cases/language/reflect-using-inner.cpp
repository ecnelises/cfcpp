/* cf-test
purpose = "Hide a block using-declaration in a more deeply nested scope."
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
int main() {
  using lib::T;
  {
    using T = int;
    static_assert(is_type_alias(^^T));
  }
  return T(42);
}
