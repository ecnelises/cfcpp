/* cf-test
purpose = "Reject a keyword as a generated member name"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    data_member_spec(^^int, {.name = "if"});
  } catch (const exception &e) {
    if (e.from() == ^^data_member_spec)
      return 42;
  }
  return 0;
}
int main() { return test(); }
