/* cf-test
purpose = "Filter private fields by the supplied access context"
clauses = ["meta.reflection.access.queries", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct X {
private:
  int i;

public:
  int j;
};
static_assert(
    nonstatic_data_members_of(^^X, access_context::current()).size() == 1);
static_assert(
    nonstatic_data_members_of(^^X, access_context::unchecked()).size() == 2);
static_assert(
    has_inaccessible_nonstatic_data_members(^^X, access_context::current()));
int main() { return 42; }
