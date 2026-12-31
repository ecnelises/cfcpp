/* cf-test
purpose = "Infer the array bound from the number of enclosing aggregates."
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
  Row rows[] = {Pair{1, 2}, Pair{3, 4}, Pair{42, 6}};
  static_assert(sizeof(rows) == 2 * sizeof(Row));
  return rows[1].values[0].x;
}
