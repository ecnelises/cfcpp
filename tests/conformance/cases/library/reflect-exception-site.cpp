/* cf-test
purpose = "Keep the call site when throwing from the library"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
#line 103
    identifier_of(^^void);
  } catch (const exception &e) {
    if (e.from() == ^^identifier_of && e.where().line() == 103)
      return 42;
  }
  return 0;
}
int main() { return test(); }
