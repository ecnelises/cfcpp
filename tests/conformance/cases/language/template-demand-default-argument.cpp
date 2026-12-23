/* cf-test
purpose = "Substitution in a default template argument needs no class layout."
clauses = ["temp.inst","temp.param"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static_assert(sizeof(T) > 8);
};
template <class T = X<int>> struct B {
  int n;
};
int main() {
  B<> a{42};
  return a.n;
}
