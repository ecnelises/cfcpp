/* cf-test
purpose = "A sibling nested class is outside the current instantiation in a method body."
clauses = ["temp.dep.type"]
mode = "diagnose"
code = "E.template.typename"
*/
template<class T> struct O {
  struct Mid {
    template<class> struct Foo {
      int x = 42;
    };
  };
  struct Other {
    int run() {
      Mid::template Foo<int> h; // cf-fail
      return h.x;
    }
  };
};
int main() { return O<int>::Other{}.run(); }
