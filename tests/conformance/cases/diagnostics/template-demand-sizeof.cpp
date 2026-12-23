/* cf-test
purpose = "Taking the size of the object needs its class definition."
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
int x = sizeof(B);
