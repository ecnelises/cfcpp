/* cf-test
purpose = "Adjust to a secondary base before binding the resulting reference."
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
  B &b = (B &)c;
  return &b == static_cast<B *>(&c) ? b.b : 1;
}
