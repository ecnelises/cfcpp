/* cf-test
purpose = "Access a private member type after expansion."
clauses = ["class.friend", "temp.variadic", "class.access.general"]
mode = "run"
result = 42
years = [26]
*/
template <class... Ts> class X {
  friend Ts...;
  using Number = int;
};
struct A {
  using N = X<A>::Number;
};
int main() { return A::N(42); }
