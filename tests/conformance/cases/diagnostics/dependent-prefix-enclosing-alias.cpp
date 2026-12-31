/* cf-test
purpose = "The enclosing class alias remains dependent in a nested method."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
struct H {
  template<class> struct Foo {
    int x = 42;
  };
};
template<class T> struct O {
  using Mid = T;
  struct Other {
    int run() {
      Mid::template Foo<int> h; // cf-fail
      return h.x;
    }
  };
};
int main() { return O<H>::Other{}.run(); }
