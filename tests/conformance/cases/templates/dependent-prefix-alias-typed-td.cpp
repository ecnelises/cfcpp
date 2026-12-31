/* cf-test
purpose = "Explicit typename selects a type through a class typedef."
clauses = ["temp.dep.type", "temp.res"]
mode = "run"
result = 42
*/
struct H {
  struct Val {
    int x = 42;
  };
  template<class> struct Foo : Val {};
};
struct Outer {
  using host = H;
};
template<class T> struct O {
  typedef T Mid;
  int run() {
    typename Mid::Val h;
    return h.x;
  }
};
int main() { return O<H>{}.run(); }
