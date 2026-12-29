/* cf-test
purpose = "Look past two nested class levels."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    struct C {
      decltype(n) z;
    };
  };
};
int main() {
  using X = A::B;
  return X::C{42}.z;
}
