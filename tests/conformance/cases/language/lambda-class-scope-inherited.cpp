/* cf-test
purpose = "Read an inherited data member from the implicit object."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct A {
  int n = 42;
};
struct X : A {
  int result = [&] { return n; }();
};
int main() {
  X x;
  return x.result;
}
