/* cf-test
purpose = "Reject qualified functions by substitution while retaining noexcept function types and qualified member pointers."
clauses = ["expr.typeid", "dcl.fct", "expr.prim.req.simple"]
mode = "run"
result = 42
*/
#include <typeinfo>
struct C { int run() const & noexcept; };
template<class T> concept Queryable = requires { typeid(T); };
using Method = int() const & noexcept;
using Other = void(int) volatile;
using Consume = void() &&;
static_assert(!Queryable<Method>);
static_assert(!Queryable<Other>);
static_assert(!Queryable<Consume>);
static_assert(Queryable<int() noexcept> && Queryable<int(&)()>);
static_assert(Queryable<decltype(&C::run)>);
int main() {
  return typeid(decltype(&C::run)) == typeid(Method C::*) ? 42 : 1;
}
