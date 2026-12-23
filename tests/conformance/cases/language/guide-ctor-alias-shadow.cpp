/* cf-test
purpose = "A constructor template parameter can hide a class member type."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class T> struct C {
  using U = char;
  template <class U> C(T, U) {}
};
int main() {
  C c(1, 42L);
  return 42;
}
