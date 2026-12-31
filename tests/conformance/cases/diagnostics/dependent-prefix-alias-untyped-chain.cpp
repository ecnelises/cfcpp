/* cf-test
purpose = "Template alone leaves a dependent block type ambiguous through two successive member aliases."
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
  using First = T;
  using Mid = First;
  int run() {
    Mid::template Foo<int> h; // cf-fail
    return h.x;
  }
};
int main() { return O<H>{}.run(); }
