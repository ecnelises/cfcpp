/* cf-test
purpose = "Direct initialization considers a deduction guide with a true explicit bool conversion."
clauses = ["dcl.fct.spec", "expr.const", "over.match.class.deduct"]
mode = "run"
result = 42
*/
struct Flag {
  constexpr explicit operator bool() const { return true; }
};
template<class T> struct X {
  int a;
  X(int n) : a(n) {}
};
explicit(Flag{}) X(int) -> X<int>;
int main() {
  X x(42);
  return x.a;
}
