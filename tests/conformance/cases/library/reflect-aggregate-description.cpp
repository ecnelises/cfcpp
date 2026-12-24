/* cf-test
purpose = "Inspect the name and type of a member description"
clauses = ["meta.reflection.define.aggregate", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
constexpr auto r = data_member_spec(^^int, {.name = "i"});
static_assert(is_data_member_spec(r));
static_assert(type_of(r) == ^^int);
static_assert(identifier_of(r) == "i");
int main() { return 42; }
