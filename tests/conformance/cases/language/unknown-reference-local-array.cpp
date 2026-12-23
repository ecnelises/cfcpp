/* cf-test
purpose = "Permit bound deduction without reading an uninitialized local array."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
template <class T, unsigned long N> constexpr int count(T (&)[N]) { return N; }
int main() {
  int a[2];
  constexpr int n = count(a);
  return n + 40;
}
