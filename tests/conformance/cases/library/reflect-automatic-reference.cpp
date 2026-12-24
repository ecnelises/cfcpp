/* cf-test
purpose = "Recover the static object referred to by a reference parameter"
clauses = ["meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
int global = 42;
consteval bool test(int &m) {
  int &r = m;
  return object_of(^^m) == object_of(^^global) &&
         object_of(^^r) == object_of(^^m);
}
static_assert(test(global));
int main() { return 42; }
