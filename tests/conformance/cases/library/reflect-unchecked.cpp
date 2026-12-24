/* cf-test
purpose = "Splice a field obtained through unchecked access"
clauses = ["meta.reflection.access.queries", "basic.splice"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
private:
  int i = 42;

public:
  int j;
};
constexpr auto r =
    nonstatic_data_members_of(^^X, access_context::unchecked())[0];
static_assert(is_private(r));
static_assert(!is_accessible(r, access_context::current()));
int main() {
  X x{};
  return x.[:r:];
}
