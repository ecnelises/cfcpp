/* cf-test
purpose = "A dependent qualifier retains its type disambiguation requirement through a member alias to a type parameter."
clauses = ["temp.dep.type", "temp.res"]
mode = "diagnose"
code = "E.template.typename"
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
    Mid::Val h; // cf-fail
    return h.x;
  }
};
int main() { return O<H>{}.run(); }
