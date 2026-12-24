/* cf-test
purpose = "Promote an integer into static storage"
clauses = ["meta.define.static"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto p = std::define_static_object(42);
static_assert(*p == 42);
int main() { return *p; }
