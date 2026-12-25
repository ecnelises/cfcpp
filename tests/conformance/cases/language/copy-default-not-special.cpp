/* cf-test
purpose = "An additional required parameter prevents a same-class reference constructor from suppressing implicit copying."
clauses = ["class.copy.ctor", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct X {
  int value;
  X() : value(42) {}
  X(const X&, int, int n = 1) : value(n) {}
};
int main() {
  X a;
  X b = a;
  return b.value;
}
