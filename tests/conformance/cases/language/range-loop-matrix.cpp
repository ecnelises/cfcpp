/* cf-test
purpose = "Complete the innermost class of a two-dimensional array before incrementing a row pointer."
clauses = ["stmt.ranged", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> struct Row {
  T x;
};
extern Row<int> a[2][2];
int f() {
  int s = 0;
  for (auto &row : a)
    for (auto &v : row)
      s += v.x;
  return s;
}
Row<int> a[2][2] = {{{8}, {10}}, {{11}, {13}}};
int main() { return f(); }
