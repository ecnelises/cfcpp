/* cf-test
purpose = "Invoke an inherited member function on the object being initialized."
clauses = ["class.base.init"]
mode = "run"
result = 42
*/
struct A {
  int n = 41;
  int f() { return n + 1; }
};
struct X : A {
  int result = [&] { return f(); }();
};
int main() {
  X x;
  return x.result;
}
