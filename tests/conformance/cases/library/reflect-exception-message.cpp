/* cf-test
purpose = "Read the diagnostic in ordinary and UTF-8 encodings"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    identifier_of(^^int);
  } catch (const exception &e) {
    if (e.what()[0] && !e.u8what().empty())
      return 42;
  }
  return 0;
}
int main() { return test(); }
