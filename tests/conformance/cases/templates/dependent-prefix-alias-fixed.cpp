/* cf-test
purpose = "A fixed member alias remains independent."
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
  using Mid = H;
  int run() {
    Mid::Val h;
    return h.x;
  }
};
int main() { return O<H>{}.run(); }
