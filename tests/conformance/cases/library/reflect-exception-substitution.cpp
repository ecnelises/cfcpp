/* cf-test
purpose = "An invalid template-id throws on substitution"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
template <class T> struct S {};
consteval int test() {
  try {
    substitute(^^S, {});
  } catch (const exception &e) {
    return 42;
  }
  return 0;
}
int main() { return test(); }
