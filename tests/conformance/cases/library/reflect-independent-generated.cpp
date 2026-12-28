/* cf-test
purpose = "Repeated use of one member description produces separate declarations and template arguments."
clauses = ["meta.reflection.member.queries", "basic.scope.scope", "meta.reflection.define.aggregate", "temp.type"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Data;
consteval {
  auto field = data_member_spec(^^int, {.name = "_"});
  define_aggregate(^^Data, {field, field});
}
constexpr auto fields = std::define_static_array(
    nonstatic_data_members_of(^^Data, access_context::current()));
static_assert(fields.size() == 2);
constexpr auto first = fields[0];
constexpr auto second = fields[1];
static_assert(first != second);
static_assert(identifier_of(first) == "_" && identifier_of(second) == "_");
template<info M> int get(Data &d) { return d.[:M:]; }

int main() {
  Data d{17, 23};
  d.[:second:] += 2;
  return get<first>(d) + get<second>(d);
}
