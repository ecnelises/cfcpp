/* cf-test
purpose = "Template alone leaves a dependent block type ambiguous through a member alias to a dependent qualified type."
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
  using Mid = typename T::host;
  int run() {
    Mid::template Foo<int> h; // cf-fail
    return h.x;
  }
};
int main() { return O<Outer>{}.run(); }
