/* cf-test
purpose = "Prefer the inner field to a member of the enclosing class."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    double n;
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  return sizeof(X) + 26;
}
