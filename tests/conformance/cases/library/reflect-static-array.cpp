/* cf-test
purpose = "Preserve a constant array extent in a static span"
clauses = ["meta.define.static"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr int x[] = {20, 22};
constexpr auto s = std::define_static_array(x);
static_assert(s.size() == 2);
static_assert(s.extent == 2);
int main() { return s[0] + s[1]; }
