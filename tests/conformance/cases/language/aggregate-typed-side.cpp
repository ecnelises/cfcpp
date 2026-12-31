/* cf-test
purpose = "Evaluate typed initializer clauses once and in order."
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
int main() {
  int n = 39;
  Row x{Pair{++n, ++n}, Pair{++n, 0}};
  return x.values[1].x;
}
