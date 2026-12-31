/* cf-test
purpose = "Preserve the terminal disambiguator of a multi-level braced conversion."
clauses = ["temp.names", "expr.type.conv"]
mode = "run"
result = 42
*/
struct S {
  template<class> struct A {
    template<class> struct Inner {
      int x = 42;
    };
  };
};
int main() { return S::template A<int>::template Inner<long>{}.x; }
