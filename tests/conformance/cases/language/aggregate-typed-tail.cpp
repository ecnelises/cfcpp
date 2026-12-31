/* cf-test
purpose = "Resume initialization at the member following an array of aggregates."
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
struct X {
  Pair p[1];
  int suffix;
};
int main() {
  X x{Pair{1, 2}, 39};
  return x.p[0].x + x.p[0].y + x.suffix;
}
