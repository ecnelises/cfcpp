/* cf-test
purpose = "Sequencing a discarded object expression preserves a returned lvalue"
clauses = ["class.static.mfct","expr.ref"]
mode = "run"
result = 42
*/
int global = 40;
struct X {
  static int &ref() { return global; }
};
X f() {
  ++global;
  return {};
}
int main() {
  ++f().ref();
  return global;
}
