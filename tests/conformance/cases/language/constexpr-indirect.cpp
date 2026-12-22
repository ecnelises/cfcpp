/* cf-test
purpose = "Constant evaluation can reach a recursive function through a parameter and a static function pointer."
clauses = ["expr.const","expr.call"]
mode = "run"
result = 42
*/
constexpr int add(int x) { return x + 1; }
constexpr auto pointer = &add;
constexpr int down(int n) { return n == 0 ? 41 : down(n - 1); }
constexpr int apply(int (*cb)(int), int n) { return cb(down(n)); }
static_assert(apply(pointer, 10) == 42);
int main() { return apply(pointer, 5); }
