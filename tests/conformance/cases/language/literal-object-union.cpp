/* cf-test
purpose = "Allow an inactive volatile variant alongside a literal nonvolatile alternative."
clauses = ["basic.types"]
mode = "run"
result = 42
*/
union Y {
  int n;
  volatile int j;
};
constexpr Y v{42};
int main() { return v.n; }
