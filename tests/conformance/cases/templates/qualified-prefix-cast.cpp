/* cf-test
purpose = "Use a static cast of an object created with a disambiguated type."
clauses = ["temp.names", "expr.type.conv"]
mode = "run"
result = 42
*/
struct S {
  template<class U> struct A {
    int x = 42;
  };
};
int main() { return static_cast<S::template A<int>>(S::template A<int>{}).x; }
