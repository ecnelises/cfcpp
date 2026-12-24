/* cf-test
purpose = "An ambiguous inherited member invalidates a dependent expression requirement."
clauses = ["expr.prim.req.simple", "class.member.lookup"]
mode = "run"
result = 42
*/
struct A {
  int value() { return 1; }
};
struct B {
  int value() { return 2; }
};
struct C : A, B {};
template <class T>
concept Unique = requires(T t) { t.value(); };
static_assert(Unique<A>);
static_assert(!Unique<C>);
int main() { return 42; }
