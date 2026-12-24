/* cf-test
purpose = "An empty static sequence has a null data pointer"
clauses = ["meta.define.static"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto s = std::define_static_array(std::array<int, 0>{});
static_assert(s.size() == 0);
static_assert(s.data() == nullptr);
int main() { return 42; }
