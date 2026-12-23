/* cf-test
purpose = "An empty initializer cannot bind the sole unknown-bound array parameter"
clauses = ["dcl.init.aggr","dcl.init.list","over.ics.list"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int (&&)[]) { return 42; }
int main() {
  return f({}); // cf-fail
}
