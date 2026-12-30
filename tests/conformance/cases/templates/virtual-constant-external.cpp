/* cf-test
purpose = "Use an out-of-class constexpr definition of a member of a class template."
clauses = ["expr.const", "temp.inst"]
mode = "run"
result = 42
*/
struct B {
  virtual constexpr int get() const = 0;
};
template<class T> struct D : B {
  constexpr int get() const override;
};
struct X {
  static constexpr int v = 42;
};
template<class T> constexpr int D<T>::get() const { return T::v; }
constexpr int test() {
  D<X> d;
  const B &b = d;
  return b.get();
}
static_assert(test() == 42);
int main() { return test(); }
