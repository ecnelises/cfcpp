/* cf-test
purpose = "The class key reaches a type in a base class behind a data member."
clauses = ["basic.lookup.elab"]
mode = "run"
result = 42
*/
struct B {
  struct M {
    int a;
  };
};
struct X : B {
  int M;
  struct M field;
};
int main() {
  X x{};
  x.field.a = 42;
  return x.field.a;
}
