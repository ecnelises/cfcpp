/* cf-test
purpose = "Address selection and a call agree on the explicit specialization of a const member template."
clauses = ["temp.expl.spec", "temp.deduct.decl", "over.over"]
mode = "run"
result = 42
*/
struct S {
  template<class T> int f(T) const { return 1; }
};
template<> int S::f<int>(int x) const { return x; }
int main() {
  int (S::*p)(int) const = &S::f;
  S s;
  return (s.*p)(40) + s.f(2);
}
