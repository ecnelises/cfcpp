/* cf-test
purpose = "Keep the member array distinct from the enclosing structure across an immediate invocation."
clauses = ["expr.const", "expr.add", "conv.array"]
mode = "run"
result = 42
*/
struct Pair {
  int n[2];
  int m;
};
constexpr Pair obj{{41, 1}, 2};
constexpr const int *p = obj.n;
consteval const int *end() { return obj.n + 2; }
int main() { return end() - p == 2 ? 42 : 1; }
