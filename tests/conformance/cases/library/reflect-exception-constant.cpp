/* cf-test
purpose = "A type itself cannot supply a reflected value"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    constant_of(^^int);
  } catch (const std::meta::exception &e) {
    return e.from() == ^^constant_of ? 42 : 1;
  }
  return 0;
}
int main() { return test(); }
