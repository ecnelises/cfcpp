/* cf-test
purpose = "Choose the active if constexpr branch from an array parameter."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
template <int N> constexpr int count(int (&)[N]) { return N; }
template <class A> int f(A &&x) {
  if constexpr (count(x) == 2)
    return 42;
  else
    return 7;
}
int main() {
  int a[2];
  return f(a);
}
