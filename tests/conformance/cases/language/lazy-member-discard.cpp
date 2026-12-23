/* cf-test
purpose = "Ignore invalid substitution in an ordinary member of a class template"
clauses = ["temp.constr.atomic"]
mode = "run"
result = 42
*/
template <class D> struct A {
  int f()
    requires(D::missing)
  {
    return 0;
  }
  int f() { return 42; }
};
int main() {
  A<int> a;
  return a.f();
}
