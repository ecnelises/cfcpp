/* cf-test
purpose = "Keep the bound of a scalar member when returning its one-past pointer from an immediate function."
clauses = ["expr.const", "expr.add", "expr.ref"]
mode = "run"
result = 42
*/
struct Pair {
  int n;
  int m;
};
constexpr Pair obj{41, 2};
constexpr const int *p = &obj.n;
consteval const int *end() { return &obj.n + 1; }
int main() { return end() - p == 1 ? 42 : 1; }
