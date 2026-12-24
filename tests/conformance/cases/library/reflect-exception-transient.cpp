/* cf-test
purpose = "Handle an invalid constant pointing into transient storage"
clauses = ["meta.reflection.exception", "meta.reflection.result"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  int x = 42;
  try {
    reflect_constant(&x);
  } catch (const exception &e) {
    if (e.from() == ^^reflect_constant<int *>)
      return x;
  }
  return 0;
}
static_assert(test() == 42);
int main() { return 42; }
