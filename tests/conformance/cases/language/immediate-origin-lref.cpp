/* cf-test
purpose = "An immediate call returning a member reference preserves the identity of its referent."
clauses = ["expr.const", "expr.add", "dcl.ref"]
mode = "run"
result = 42
*/
struct Pair {
  int n;
  int m;
};
constexpr Pair obj{41, 2};
constexpr const int *p = &obj.n;
consteval const int &get() { return obj.n; }
int main() { return &get() - p == 0 ? 42 : 1; }
