/* cf-test
purpose = "Stop at the nearest enclosing class with a declaration."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    double n;
    struct C {
      decltype(n) z;
    };
  };
};
int main() {
  using X = A::B;
  return sizeof(X::C) + 34;
}
