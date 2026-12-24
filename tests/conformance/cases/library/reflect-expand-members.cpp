/* cf-test
purpose = "Expand field reflections to read a runtime object"
clauses = ["meta.define.static", "meta.reflection.member.queries", "stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct S {
  int x, y;
};
constexpr auto fields = std::define_static_array(
    nonstatic_data_members_of(^^S, access_context::current()));
static_assert(fields.size() == 2);
int main() {
  S s{20, 22};
  int n = 0;
  template for (constexpr auto m : fields) { n += s.[:m:]; }
  return n;
}
