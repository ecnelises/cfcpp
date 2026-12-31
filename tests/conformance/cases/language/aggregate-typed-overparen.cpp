/* cf-test
purpose = "Parenthesized aggregate initialization cannot elide array braces."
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
  Row x(Pair{}, Pair{}); // cf-fail
}
