/* cf-test
purpose = "Construct the enclosing type in a reference default before its constructor declaration."
clauses = ["class.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
struct Number {
  int read(const Number &fallback = Number()) const { return fallback.value; }
  Number() : value(42) {}
  int value;
};
int main() {
  Number n;
  return n.read();
}
