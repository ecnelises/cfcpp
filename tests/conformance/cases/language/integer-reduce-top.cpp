/* cf-test
purpose = "Reduce unsigned top bit constants at the full machine width."
clauses = ["intro.execution", "expr.mul", "expr.shift"]
mode = "run"
result = 42
*/
using U = unsigned long long;
U f(U x) {
  U p = 1ull << 63;
  return x / p + x % p + p * x;
}
int main() {
  return f((1ull << 63) + 41) == (1ull << 63) + 42 && f(42) == 42 ? 42 : 1;
}
