/* cf-test
purpose = "Use the deduced class binding to evaluate a static member in a constraint."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class T> struct X {
  using Value = typename T::value;
  static constexpr int width = sizeof(Value);
  constexpr X(T)
    requires(width > 2)
  {}
};
struct A {
  using value = int;
};
struct B {
  using value = char;
};
template <class T>
concept Accepts = requires(T t) { X(t); };
static_assert(Accepts<A>);
static_assert(!Accepts<B>);
int main() { return 42; }
