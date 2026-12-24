/* cf-test
purpose = "Define a static string with one terminator"
clauses = ["meta.define.static", "meta.string.literal"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto p = std::define_static_string("abc");
static_assert(p[0] == 'a' && p[3] == 0);
static_assert(!std::is_string_literal(p));
int main() { return p[2] - 57; }
