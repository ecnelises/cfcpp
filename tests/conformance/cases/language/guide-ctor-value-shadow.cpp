/* cf-test
purpose = "A constructor argument can hide a static data member in a constraint."
clauses = ["over.match.class.deduct", "temp.deduct.guide", "temp.constr.decl"]
mode = "run"
result = 42
*/
template <class T> struct C {
  static constexpr int size = 2;
  template <class X>
  C(T, X size)
    requires(sizeof(size) > 3)
  {}
};
int main() {
  C c(1, 42L);
  return 42;
}
