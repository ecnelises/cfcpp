/* cf-test
purpose = "Report the exact specialization on an invalid extraction"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    extract<int>(^^int);
  } catch (const exception &e) {
    if (e.from() == ^^extract<int>)
      return 42;
  }
  return 0;
}
int main() { return test(); }
