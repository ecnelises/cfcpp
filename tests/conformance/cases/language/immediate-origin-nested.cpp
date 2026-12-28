/* cf-test
purpose = "Use the innermost array row for arithmetic on a one-past immediate result."
clauses = ["expr.const", "expr.add", "conv.array"]
mode = "run"
result = 42
*/
struct Grid {
  int n[2][3];
  int other;
};
constexpr Grid value{{{1, 2, 3}, {11, 12, 19}}, 0};
constexpr const int *start = value.n[1];
consteval const int *end_row() { return value.n[1] + 3; }
int main() {
  return end_row() - start == 3 ? end_row()[-3] + end_row()[-2] + end_row()[-1]
                                : 1;
}
