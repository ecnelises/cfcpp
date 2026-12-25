/* cf-test
purpose = "Count whole array elements after brace elision including the partial final row"
clauses = ["dcl.init.aggr"]
mode = "run"
result = 42
*/
using Rows = int[][2];
constexpr Rows a{1, 2, {3, 4}, 5};
static_assert(sizeof(a) == 3 * 2 * sizeof(int));
static_assert(a[2][1] == 0 && a[1][0] == 3);
int main() {
  Rows b{40, 1, 2};
  return b[0][0] + b[1][0] + b[1][1];
}
