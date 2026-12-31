/* cf-test
purpose = "A fixed class typedef keeps a known type."
clauses = ["temp.dep.type"]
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
  typedef H Mid;
  int run() {
    Mid::Val h;
    return h.x;
  }
};
int main() { return O<H>{}.run(); }
