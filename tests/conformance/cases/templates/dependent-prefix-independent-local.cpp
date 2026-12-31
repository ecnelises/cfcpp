/* cf-test
purpose = "A namespace-scope class stays independent in a nested method."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
struct Mid {
  template<class> struct Foo {
    int x = 42;
  };
};
template<class T> struct O {
  struct Other {
    int run() {
      Mid::Foo<int> h;
      return h.x;
    }
  };
};
int main() { return O<int>::Other{}.run(); }
