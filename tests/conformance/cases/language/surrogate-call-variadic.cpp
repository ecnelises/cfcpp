/* cf-test
purpose = "A fixed argument conversion beats an ellipsis conversion."
clauses = ["over.call.object", "over.ics.rank"]
mode = "run"
result = 42
*/
int fallback(int, ...) { return 1; }
int sum(int n, double d) { return n + int(d); }
using Var = int (*)(int, ...);
using Fixed = int (*)(int, double);
struct Task {
  operator Var() const { return fallback; }
  operator Fixed() const { return sum; }
};
int main() { return Task{}(40, 2); }
