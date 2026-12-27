/* cf-test
purpose = "The auto introducing a fixed trailing return type does not introduce a template parameter."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call"]
mode = "run"
result = 42
*/
int base() { return 40; }
int call(auto (*p)() -> int, auto x) { return p() + x; }
int main() { return call(base, 2); }
