/* cf-test
purpose = "Call a state-independent method through an externally defined reference."
clauses = ["expr.const"]
mode = "run"
result = 42
years = [23,26]
*/
struct X {
  constexpr int f() const { return 42; }
  int n;
};
extern X &x;
static_assert(x.f() == 42);
int main() { return 42; }
