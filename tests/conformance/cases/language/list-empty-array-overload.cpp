/* cf-test
purpose = "An empty list can initialize the fixed bound array in the overload set"
clauses = ["dcl.init.aggr","over.ics.list","over.ics.rank"]
mode = "run"
result = 42
hosted = false
*/
int f(int (&&a)[]) { return 0; }
int f(int (&&a)[2]) { return 42 + a[0]; }
int main() { return f({}); }
