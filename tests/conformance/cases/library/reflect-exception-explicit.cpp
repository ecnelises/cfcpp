/* cf-test
purpose = "Catch an explicitly constructed reflection exception"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    throw exception("bad", ^^int);
  } catch (const exception &e) {
    if (e.from() == ^^int)
      return 42;
  }
  return 0;
}
int main() { return test(); }
