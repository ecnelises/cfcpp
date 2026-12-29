/* cf-test
purpose = "An unrelated sibling is outside the lookup path."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct C {
    double n;
  };
  struct B {
    decltype(n) z;
  };
};
int main() {
  using X = A::B;
  return sizeof(X) + 38;
}
