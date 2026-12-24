/* cf-test
purpose = "An ambiguous inherited type invalidates a dependent type requirement."
clauses = ["expr.prim.req.type", "class.member.lookup"]
mode = "run"
result = 42
*/
struct A {
  using Alias = int;
};
struct B {
  using Alias = long;
};
struct C : A, B {};
template <class T>
concept Unique = requires { typename T::Alias; };
static_assert(Unique<A>);
static_assert(!Unique<C>);
int main() { return 42; }
