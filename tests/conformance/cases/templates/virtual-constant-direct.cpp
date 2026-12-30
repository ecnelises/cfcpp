/* cf-test
purpose = "Keep a direct call to the same constexpr function valid."
clauses = ["expr.const", "class.virtual"]
mode = "run"
result = 42
*/
struct B {
  virtual constexpr int get() const = 0;
};
template<class T> struct D : B {
  constexpr int get() const override { return T::v; }
};
struct X {
  static constexpr int v = 42;
};
constexpr int call(const B &b) { return b.get(); }
constexpr int test() {
  D<X> d;
  return d.get();
}
static_assert(test() == 42);
int main() { return test(); }
