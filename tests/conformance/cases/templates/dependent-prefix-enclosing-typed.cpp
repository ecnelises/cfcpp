/* cf-test
purpose = "The enclosing class alias can be qualified explicitly."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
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
      typename Mid::template Foo<int> h;
      return h.x;
    }
  };
};
int main() { return O<H>::Other{}.run(); }
