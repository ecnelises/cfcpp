/* cf-test
purpose = "An injected name of the current instantiation needs no disambiguators."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct O {
  template<class> struct Foo {
    int x = 42;
  };
  struct Other {
    int run() {
      O::Foo<int> h;
      return h.x;
    }
  };
};
int main() { return O<int>::Other{}.run(); }
