/* cf-test
purpose = "Retain the implementation inherited from a dependent base."
clauses = ["expr.const", "class.derived"]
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
template<class T> struct E : D<T> {};
constexpr int call(const B &b) { return b.get(); }
constexpr int test() {
  E<X> d;
  B &b = d;
  return b.get();
}
static_assert(test() == 42);
int main() { return test(); }
