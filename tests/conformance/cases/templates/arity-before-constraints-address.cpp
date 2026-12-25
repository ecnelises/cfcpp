/* cf-test
purpose = "An explicit specialization without a target can denote a function with required parameters."
clauses = ["over.match.viable", "temp.deduct", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
template<class T> T pick(T n, int k) { return n + k; }
int main() {
  auto f = &pick<int>;
  return f(40, 2);
}
