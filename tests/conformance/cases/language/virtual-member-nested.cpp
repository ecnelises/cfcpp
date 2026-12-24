/* cf-test
purpose = "Find a static member of the class enclosing a nested specialization"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
template <class T> struct Root {
  virtual int v() { return T::callback(); }
};
struct A {
  struct B {
    Root<A> r;
  };
  static int callback() { return 42; }
};
int main() {
  A::B x;
  return x.r.v();
}
