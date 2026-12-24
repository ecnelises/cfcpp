/* cf-test
purpose = "Report the calling function for an invalid size query"
clauses = ["meta.reflection.exception", "expr.const.core"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
consteval int test() {
  try {
    size_of(^^void);
  } catch (const exception &e) {
    return e.where().function_name() == std::string_view("test") ? 42 : 1;
  }
  return 0;
}
int main() { return test(); }
