/* cf-test
purpose = "Designate a derived class when checking protected member access"
clauses = ["meta.reflection.access.context", "meta.reflection.access.queries"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
struct A {
protected:
  int x;

public:
  static constexpr auto m = ^^x;
};
struct B : A {
  static consteval auto context() { return access_context::current(); }
};
static_assert(!is_accessible(A::m, B::context()));
static_assert(is_accessible(A::m, B::context().via(^^B)));
int main() { return 42; }
