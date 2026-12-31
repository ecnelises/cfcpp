/* cf-test
purpose = "Use an available conversion to a nested aggregate before descending to its members."
clauses = ["dcl.init.aggr", "dcl.init.list"]
mode = "run"
result = 42
*/
struct Pair {
  int x, y;
};
struct Row {
  Pair values[2];
};
struct Q {
  int x;
  constexpr operator Pair() const { return Pair{x, x}; }
};
int main() {
  Row x{Q{2}, Q{40}};
  return x.values[0].x + x.values[1].x;
}
