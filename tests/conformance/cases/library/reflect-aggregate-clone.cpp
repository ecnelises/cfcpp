/* cf-test
purpose = "Generate an aggregate from the field names and types of another class"
clauses = ["meta.reflection.define.aggregate", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct Pair {
  int first, second;
};
struct Clone;
consteval {
  std::vector<info> v;
  for (auto m : nonstatic_data_members_of(^^Pair, access_context::current()))
    v.push_back(data_member_spec(type_of(m), {.name = identifier_of(m)}));
  define_aggregate(^^Clone, v);
}
int main() {
  Clone c{15, 27};
  return c.first + c.second;
}
