/* cf-test
purpose = "Reflect the local object hiding a namespace using-declaration."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
namespace lib {
int n;
}
using lib::n;
int main() {
  int n = 42;
  static_assert(!has_linkage(^^n));
  return n;
}
