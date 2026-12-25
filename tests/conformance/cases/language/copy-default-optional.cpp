/* cf-test
purpose = "An explicit trailing argument replaces the default during direct initialization."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct X {
  int n;
  X() : n(0) {}
  X(const X&, int number = 1) : n(number) {}
};
int main() {
  X x;
  X y(x, 42);
  return y.n;
}
