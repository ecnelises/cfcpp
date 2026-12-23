/* cf-test
purpose = "Destroy an explicitly initialized member on deletion through a base."
clauses = ["class.dtor","expr.delete"]
mode = "run"
result = 42
hosted = true
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
struct B {
  virtual ~B() {}
};
template <class T> struct D : B {
  X<T> x;
  D() : x(42) {}
};
int main() {
  B *p = new D<int>;
  delete p;
  return total;
}
