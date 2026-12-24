/* cf-test
purpose = "A designating class must be complete"
clauses = ["meta.reflection.access.context", "meta.reflection.access.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A;
consteval int test() {
  int cnt = 0;
  try {
    access_context::current().via(^^A);
  } catch (const exception &e) {
    if (e.from() == ^^access_context::via)
      ++cnt;
  }
  try {
    access_context::current().via(^^int);
  } catch (const exception &e) {
    if (e.from() == ^^access_context::via)
      ++cnt;
  }
  return cnt;
}
static_assert(test() == 2);
int main() { return 42; }
