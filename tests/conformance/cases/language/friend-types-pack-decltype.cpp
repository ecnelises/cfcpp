/* cf-test
purpose = "Compute a separate friend type for each decltype operand."
clauses = ["class.friend", "temp.variadic", "dcl.type.decltype"]
mode = "run"
result = 42
years = [26]
*/
template <class... Ts> class X {
  friend decltype(Ts())...;
  int n = 42;
};
struct A {
  static int get(X<A> x) { return x.n; }
};
int main() { return A::get({}); }
