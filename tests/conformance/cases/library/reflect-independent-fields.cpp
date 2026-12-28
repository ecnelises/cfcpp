/* cf-test
purpose = "Keep name-independent data members distinct for annotations, splices and member pointer extraction."
clauses = ["meta.reflection.member.queries", "basic.scope.scope", "meta.reflection.extract", "dcl.attr.annotation"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>
using namespace std::meta;
struct Data {
  [[=17]] int _;
  [[=25]] int _;
};
constexpr auto fields = std::define_static_array(
    nonstatic_data_members_of(^^Data, access_context::current()));
static_assert(fields.size() == 2);
constexpr auto first = fields[0];
constexpr auto second = fields[1];
static_assert(first != second);
static_assert(identifier_of(first) == "_" && identifier_of(second) == "_");
static_assert(annotations_of(first).size() == 1);
static_assert(annotations_of(second).size() == 1);
static_assert(offset_of(first).bytes < offset_of(second).bytes);

int main() {
  Data d{extract<int>(annotations_of(first)[0]),
         extract<int>(annotations_of(second)[0])};
  auto a = extract<int Data::*>(first);
  auto b = extract<int Data::*>(second);
  if (a == b || &d.[:first:] != &(d.*a) || &d.[:second:] != &(d.*b))
    return 1;
  return d.[:first:] + d.[:second:];
}
