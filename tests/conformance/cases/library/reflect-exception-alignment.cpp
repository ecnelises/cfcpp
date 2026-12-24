/* cf-test
purpose = "Reject a member alignment below its natural alignment"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    data_member_spec(^^int, {.name = "abc", .alignment = 2});
  } catch (exception const &) {
    return 42;
  }
  return 0;
}
int main() { return test(); }
