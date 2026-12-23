/* cf-test
purpose = "Evaluate an entire aggregate when a default member initializer depends on an earlier subobject."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
struct S {
  int x;
  int y = twice(x);
};
int main() { return S{21}.y; }
