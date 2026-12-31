/* cf-test
purpose = "Reject excess typed clauses after an array member is full."
clauses = ["dcl.init.aggr", "dcl.init.list"]
mode = "diagnose"
code = "E.sema"
*/
struct Pair {
  int x, y;
};
struct Row {
  Pair values[2];
};
int main() {
  Row x{Pair{}, Pair{}, Pair{}}; // cf-fail
}
