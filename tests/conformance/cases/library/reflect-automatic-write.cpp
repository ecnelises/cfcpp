/* cf-test
purpose = "An extracted reference designates the original local"
clauses = ["meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int f() {
  int x = 9;
  int &y = x;
  extract<int &>(^^y) = 42;
  return x;
}
static_assert(f() == 42);
int main() { return 42; }
