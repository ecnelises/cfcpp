/* cf-test
purpose = "Handle independent failures during one constant evaluation"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  int n = 0;
  try {
    enumerators_of(^^int);
  } catch (const exception &) {
    n = 40;
  }
  try {
    identifier_of(^^::);
  } catch (const exception &) {
    n += 2;
  }
  return n;
}
int main() { return test(); }
