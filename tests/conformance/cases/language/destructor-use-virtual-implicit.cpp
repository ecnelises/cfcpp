/* cf-test
purpose = "Destroy derived members through an implicit virtual destructor."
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
  virtual ~B() = default;
};
template <class T> struct D : B {
  X<T> x{42};
};
int main() {
  B *p = new D<int>;
  delete p;
  return total;
}
