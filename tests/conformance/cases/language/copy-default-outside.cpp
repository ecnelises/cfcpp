/* cf-test
purpose = "The declaration supplies the default and the out-of-class definition retains its use."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct X {
  int value;
  X() : value(0) {}
  X(const X&, int n = 42);
};
X::X(const X&, int n) : value(n) {}
int main() {
  X x;
  X y = x;
  return y.value;
}
