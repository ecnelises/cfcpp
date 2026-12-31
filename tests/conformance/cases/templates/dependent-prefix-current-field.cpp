/* cf-test
purpose = "An enclosing class can supply a known template to a nested class field."
clauses = ["temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct O {
  template<class> struct Foo {
    int x = 42;
  };
  struct Other {
    O::Foo<int> h;
    int run() { return h.x; }
  };
};
int main() { return O<int>::Other{}.run(); }
