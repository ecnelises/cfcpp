/* cf-test
purpose = "Check the initial code point of a generated member name"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    data_member_spec(^^int, {.name = u8"0123"});
  } catch (exception const &) {
    return 42;
  }
  return 0;
}
int main() { return test(); }
