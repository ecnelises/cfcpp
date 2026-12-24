/* cf-test
purpose = "Construct a UTF-8 diagnostic with a default source location"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
#line 117
  exception e(u8"你好", ^^int);
  return e.u8what() == u8"你好" && e.where().line() == 117 ? 42 : 0;
}
int main() { return test(); }
