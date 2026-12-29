/* cf-test
purpose = "Qualify an implicit member in the body of its own class."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int n;
  void set(B b) { B::operator=(b); }
};
int main() {
  B b{0};
  b.set(B{42});
  return b.n;
}
