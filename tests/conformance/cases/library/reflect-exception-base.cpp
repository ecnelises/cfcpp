/* cf-test
purpose = "Catch an invalid parent query through the exception base"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    parent_of(^^::);
  } catch (const std::exception &e) {
    if (e.what() != nullptr)
      return 42;
  }
  return 0;
}
int main() { return test(); }
