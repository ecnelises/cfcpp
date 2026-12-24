/* cf-test
purpose = "A reflection trait requires a type argument"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    is_void_type(^^::);
  } catch (const exception &e) {
    if (e.from() == ^^is_void_type)
      return 42;
  }
  return 0;
}
int main() { return test(); }
