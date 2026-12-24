/* cf-test
purpose = "Sum member sizes independently of record padding"
clauses = ["meta.reflection.member.queries", "meta.reflection.layout"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
  int n;
  double cost;
};
consteval int n(info t) {
  int r = 0;
  for (auto i : nonstatic_data_members_of(t, access_context::current())) {
    if (is_public(i))
      r += size_of(i);
  }
  return r;
}
static_assert(n(^^X) == 12);
int main() { return 42; }
