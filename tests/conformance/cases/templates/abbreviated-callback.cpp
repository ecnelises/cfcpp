/* cf-test
purpose = "Deduce the result of a callback from its pointer type."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call"]
mode = "run"
result = 42
*/
int next(int n) { return n + 1; }
int call(auto (*p)(int)) { return p(41); }
int main() { return call(next); }
