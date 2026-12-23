/* cf-test
purpose = "Invoke both the final overrider and its member cleanup through delete this."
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
  void dispose() { delete this; }
};
template <class T> struct D final : B {
  ~D() { total += 2; }
  X<T> x{40};
};
int main() {
  B *p = new D<int>;
  p->dispose();
  return total;
}
