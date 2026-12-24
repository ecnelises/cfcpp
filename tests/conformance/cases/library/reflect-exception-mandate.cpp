/* cf-test
purpose = "A sign transformation on bool fails before instantiation"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    make_signed(^^bool);
  } catch (const exception &e) {
    return 42;
  }
  return 0;
}
int main() { return test(); }
