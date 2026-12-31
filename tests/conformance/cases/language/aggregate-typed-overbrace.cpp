/* cf-test
purpose = "An explicitly braced array member consumes a whole initializer clause."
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
  Row x{{Pair{}}, Pair{}}; // cf-fail
}
