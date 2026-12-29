/* cf-test
purpose = "Call an unqualified implicit assignment in its class body."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int n;
  void set(B b) { operator=(b); }
};
int main() {
  B b{0};
  b.set(B{42});
  return b.n;
}
