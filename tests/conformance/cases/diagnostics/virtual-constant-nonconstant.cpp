/* cf-test
purpose = "Reject a non-constant call in a reached final overrider."
clauses = ["expr.const", "class.virtual"]
mode = "diagnose"
code = "E.constexpr"
*/
struct B {
  virtual constexpr int get() const = 0;
};
template<class T> struct D : B {
  constexpr int get() const override { return T::run(); } // cf-fail
};
struct X {
  static int run() { return 42; }
};
constexpr int call(const B &b) { return b.get(); }
constexpr int test() {
  D<X> d;
  B &b = d;
  return b.get();
}
static_assert(test() == 42);
int main() { return test(); }
