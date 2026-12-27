/* cf-test
purpose = "Deduction distinguishes const and non-const implicit object parameters for overloaded member templates."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct S {
  template<class T> int f(T n) const { return 1; }
  template<class T> int f(T n) { return 2; }
};
template<> int S::f<int>(int n) const { return n; }
int main() {
  const S a{};
  S b;
  return a.f(40) + b.f(9);
}
