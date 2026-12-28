/* cf-test
purpose = "Direct lookup of a repeated generated name-independent member is ambiguous."
clauses = ["meta.reflection.member.queries", "basic.scope.scope", "meta.reflection.define.aggregate"]
years = [26]
mode = "diagnose"
code = "E.class.ambiguous"
*/
#include <meta>
using namespace std::meta;
struct Data;
consteval {
  auto field = data_member_spec(^^int, {.name = "_"});
  define_aggregate(^^Data, {field, field});
}
int read(Data const &d) {
  return d._; // cf-fail
}
