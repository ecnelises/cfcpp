/* cf-test
purpose = "Prefer a field to a namespace variable with a different type."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
double n;
struct A {
  int n;
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  return sizeof(X) + 38;
}
