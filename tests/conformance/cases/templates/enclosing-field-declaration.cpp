/* cf-test
purpose = "Use a field declaration in the type of a nested field."
clauses = ["basic.lookup.unqual", "dcl.type.decltype"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  return X{42}.x;
}
