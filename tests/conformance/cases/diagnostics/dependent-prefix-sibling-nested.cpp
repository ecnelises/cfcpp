/* cf-test
purpose = "A nested class template sees a dependent sibling type."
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
  template<class> struct Other {
    int run() {
      Mid::template Foo<int> h; // cf-fail
      return h.x;
    }
  };
};
int main() { return O<int>::Other<int>{}.run(); }
