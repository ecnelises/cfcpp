/* cf-test
purpose = "Call an implicit operation on an explicit this expression."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct B {
  int n;
  void set(B b) { this->operator=(b); }
};
int main() {
  B b{0};
  b.set(B{42});
  return b.n;
}
