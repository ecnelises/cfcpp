/* cf-test
purpose = "A class constant captures the fields at the time of the query"
clauses = ["meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
  int x;
};
consteval int run() {
  A a{40};
  auto r = constant_of(^^a);
  a.x += 2;
  return extract<A>(r).x + (extract<A>(^^a).x - 40);
}
static_assert(run() == 42);
int main() { return 42; }
