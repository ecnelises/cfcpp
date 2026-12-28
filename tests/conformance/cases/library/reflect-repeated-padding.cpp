/* cf-test
purpose = "Enumerate each injected unnamed bit-field in declaration order even if its description and location repeat."
clauses = ["meta.reflection.member.queries", "basic.scope.scope", "meta.reflection.define.aggregate", "class.bit"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Data;
consteval {
  auto pad = data_member_spec(^^unsigned, {.bit_width = 3});
  define_aggregate(^^Data, {pad, pad, data_member_spec(^^int, {.name = "n"})});
}
constexpr auto all = std::define_static_array(
    members_of(^^Data, access_context::current()));
static_assert(all[0] != all[1]);
static_assert(is_bit_field(all[0]) && is_bit_field(all[1]));
static_assert(!has_identifier(all[0]) && !has_identifier(all[1]));
static_assert(identifier_of(all[2]) == "n");
static_assert(nonstatic_data_members_of(^^Data, access_context::current()).size() == 1);
int main() { return Data{42}.n; }
