/* cf-test
purpose = "Copy a non-array character range into static storage"
clauses = ["meta.define.static"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto p = std::define_static_string(std::string_view("42"));
static_assert(p[1] == '2' && p[2] == 0);
int main() { return 42; }
