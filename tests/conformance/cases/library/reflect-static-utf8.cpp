/* cf-test
purpose = "Promote a UTF-8 literal with a single terminator"
clauses = ["meta.define.static"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto a = std::define_static_string(u8"你好");
static_assert(a[6] == 0);
int main() { return 42; }
