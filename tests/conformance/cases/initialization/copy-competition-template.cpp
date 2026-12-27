/* cf-test
purpose = "Prefer a non-template conversion or constructor when the argument conversions are indistinguishable."
clauses = ["over.match.copy", "over.match.best", "temp.over"]
mode = "run"
result = 42
*/
struct A;
struct X {
  int n;
  template<class U> X(U &) : n(1) {}
  X(int v) : n(v) {}
};
struct A {
  operator X() { return 20; }
};
struct B {
  template<class T> operator T() { return T(2); }
};
struct Y {
  int n;
  Y(B &) : n(22) {}
  Y(int v) : n(v) {}
};
int main() {
  A a;
  B b;
  X x = a;
  Y y = b;
  return x.n + y.n;
}
