/* cf-test
purpose = "Preserve origin and message across an exception copy"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  exception x("abc", ^^int);
  exception y(x);
  return y.u8what() == u8"abc" && y.from() == ^^int ? 42 : 0;
}
int main() { return test(); }
