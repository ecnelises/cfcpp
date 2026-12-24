/* cf-test
purpose = "Rebind reflected declarations on each loop iteration"
clauses = ["meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int f() {
  int sum = 0;
  for (int i = 0; i < 7; ++i) {
    int j = 2 * i;
    sum += extract<int>(^^j);
  }
  return sum;
}
static_assert(f() == 42);
int main() { return 42; }
