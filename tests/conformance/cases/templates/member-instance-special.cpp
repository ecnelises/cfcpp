/* cf-test
purpose = "A member specialization supplies its own body and retains the implicit object."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct S {
  int n;
  template<class T> int f(T) { return 0; }
};
template<> int S::f<int>(int x) { return this->n + x; }
int main() { return S{40}.f(2); }
