/* cf-test
purpose = "Reverse a nonzero base adjustment in cast notation."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct A {
  int a = 3;
};
struct B {
  int b = 42;
};
struct C : A, B {};
int main() {
  C c;
  B &b = c;
  C &d = (C &)b;
  return &d == &c ? d.b : 1;
}
