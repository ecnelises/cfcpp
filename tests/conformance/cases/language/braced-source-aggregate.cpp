/* cf-test
purpose = "Group two integer members of a nested aggregate as one constructor argument."
clauses = ["over.match.list", "dcl.init.aggr"]
mode = "run"
result = 42
*/
struct Pair {
  int x, y;
};
struct Members {
  Pair p;
};
struct Object {
  int n;
  explicit Object(Members v) : n(v.p.x + v.p.y) {}
};
int main() {
  Object item({{10, 32}});
  return item.n;
}
