/* cf-test
purpose = "Expand types from an array at runtime"
clauses = ["stmt.expand", "dcl.type.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
#include <array>
constexpr std::array a{^^int, ^^short};
static_assert(a[0] == ^^int);
int main() {
  int n = 0;
  template for (constexpr auto t : a) { n += sizeof(typename[:t:]); }
  return n * 7;
}
