/* cf-test
purpose = "Order matching member templates by their function types before installing an explicit specialization."
clauses = ["temp.expl.spec", "temp.deduct.decl", "temp.func.order"]
mode = "run"
result = 42
*/
struct S {
  template<class T> int f(T) { return 1; }
  template<class T> int f(T *) { return 2; }
};
template<> int S::f<>(int *) { return 42; }
int main() {
  S s;
  int x = 0;
  return s.f(&x);
}
