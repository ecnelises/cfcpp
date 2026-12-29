/* cf-test
purpose = "Round trip between references to unrelated record types without reading the intermediate object."
clauses = ["expr.cast"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
struct B {
  int y;
};
int main() {
  A a{42};
  auto &b = (B &)a;
  return &(A &)b == &a ? 42 : 1;
}
