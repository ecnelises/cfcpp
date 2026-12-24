/* cf-test
purpose = "Check missing names, integral types and bit-field widths"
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
    data_member_spec(^^int, {});
  } catch (exception const &) {
    ++n;
  }
  try {
    data_member_spec(^^int, {.name = "abc", .bit_width = 0});
  } catch (exception const &) {
    ++n;
  }
  try {
    data_member_spec(^^float, {.name = "f", .bit_width = 4});
  } catch (exception const &) {
    ++n;
  }
  return n * 14;
}
int main() { return test(); }
