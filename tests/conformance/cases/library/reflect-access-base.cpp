/* cf-test
purpose = "Account for the path to a base and ignore using-declarations"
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
struct B : private A {
public:
  using A::x;
};
struct C : A {};
constexpr auto u = access_context::current();
static_assert(!is_accessible(^^A::x, u.via(^^B)));
static_assert(is_accessible(^^A::x, u.via(^^C)));
static_assert(!is_accessible(bases_of(^^B, access_context::unchecked())[0], u));
static_assert(is_accessible(^^A::x, access_context::unchecked().via(^^B)));
int main() { return 42; }
