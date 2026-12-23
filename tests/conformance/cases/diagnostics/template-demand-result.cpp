/* cf-test
purpose = "A by-value function definition needs the result type layout."
clauses = ["temp.inst","dcl.pre"]
mode = "diagnose"
code = "E.static_assert"
*/
template <class T> struct A {
  static_assert(sizeof(T) > 10); // cf-fail
  T x;
  using type = T;
  operator int() const { return x; }
  A &operator=(T value) {
    x = value;
    return *this;
  }
};
using B = A<int>;
B g() { return {}; }
