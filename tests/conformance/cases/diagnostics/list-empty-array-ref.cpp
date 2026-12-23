/* cf-test
purpose = "An empty initializer cannot supply an array bound for a reference"
clauses = ["dcl.init.aggr","dcl.init.list","dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
int main() {
  int(&&a)[] = {}; // cf-fail
}
