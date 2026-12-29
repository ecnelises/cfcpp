/* cf-test
purpose = "Parenthesized decltype denotes a reference to the field type."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct A {
  int n;
  struct B {
    decltype((n)) x;
  };
};
int main() {
  using X = A::B;
  int a = 42;
  X r{a};
  return r.x;
}
