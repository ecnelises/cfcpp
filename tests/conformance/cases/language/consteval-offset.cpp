/* cf-test
purpose = "Materialize a pointer with a nonzero addend into a global array."
clauses = ["expr.const","dcl.constexpr"]
mode = "run"
result = 42
hosted = false
*/
consteval int twice(int i) { return i * 2; }
int data[] = {0, 42};
consteval int *get(int n) { return data + n; }
int main() { return *get(1); }
