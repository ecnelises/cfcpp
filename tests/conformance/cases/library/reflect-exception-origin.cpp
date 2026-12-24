/* cf-test
purpose = "Identify the query whose precondition failed"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    type_of(^^int);
  } catch (const exception &e) {
    if (e.from() == ^^type_of)
      return 42;
  }
  return 0;
}
int main() { return test(); }
