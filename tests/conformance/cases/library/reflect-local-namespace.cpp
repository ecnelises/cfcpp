/* cf-test
purpose = "Reflect a local namespace alias separately from its target"
clauses = ["meta.reflection.scope", "meta.reflection.queries", "expr.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
namespace Top {}
consteval bool check() {
  namespace N = Top;
  return dealias(^^N) == ^^Top &&identifier_of(^^N) == "N" &&
         parent_of(^^N) == current_function();
}
static_assert(check());
int main() { return 42; }
