/* cf-test
purpose = "Continue brace elision with scalar clauses after a typed expression."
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
  Row r{Pair{12, 2}, 11, 17};
  return r.values[0].x + r.values[0].y + r.values[1].x + r.values[1].y;
}
