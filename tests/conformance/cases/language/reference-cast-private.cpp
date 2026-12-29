/* cf-test
purpose = "Adjust to an unambiguous private base in cast notation."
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
struct C : A, private B {
  B *p() { return this; }
};
int main() {
  C c;
  B &b = (B &)c;
  return &b == c.p() ? b.b : 1;
}
