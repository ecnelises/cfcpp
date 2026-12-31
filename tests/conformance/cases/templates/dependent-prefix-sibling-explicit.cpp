/* cf-test
purpose = "A sibling class template-id can be introduced with both disambiguators."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct O {
  struct Mid {
    template<class> struct Foo {
      int x = 42;
    };
  };
  struct Other {
    int run() {
      typename Mid::template Foo<int> h;
      return h.x;
    }
  };
};
int main() { return O<int>::Other{}.run(); }
