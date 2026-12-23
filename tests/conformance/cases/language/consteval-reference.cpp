/* cf-test
purpose = "Preserve the identity of a mutable static object returned by reference."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int data = 0;
consteval int &get() { return data; }
int main() {
  get() = 42;
  return data;
}
