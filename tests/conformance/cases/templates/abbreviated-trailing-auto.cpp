/* cf-test
purpose = "A placeholder in a callback's trailing return type supplies its single invented parameter."
clauses = ["dcl.fct", "dcl.spec.auto", "temp.deduct.call"]
mode = "run"
result = 42
years = [26]
*/
int next(int x) { return x + 1; }
int call(auto (*p)(int) -> auto) { return p(41); }
int main() { return call(next); }
