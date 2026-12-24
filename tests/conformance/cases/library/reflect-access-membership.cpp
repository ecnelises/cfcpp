/* cf-test
purpose = "A designating class must contain the member even under unchecked access"
clauses = ["meta.reflection.access.context", "meta.reflection.access.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
  int x;
};
struct B {
  int y;
};
constexpr auto u = access_context::unchecked().via(^^B);
static_assert(u.designating_class() == ^^B);
static_assert(!is_accessible(^^A::x, u));
static_assert(is_accessible(^^A::x, u.via({})));
static_assert(is_accessible(^^B::y, u));
static_assert(has_inaccessible_nonstatic_data_members(^^A, u));
int main() { return 42; }
