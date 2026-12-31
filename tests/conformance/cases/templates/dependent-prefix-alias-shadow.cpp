/* cf-test
purpose = "A local alias to a fixed class hides the dependent member alias."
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
  using Mid = T;
  int run() {
    using Mid = H;
    Mid::Val h;
    return h.x;
  }
};
int main() { return O<H>{}.run(); }
