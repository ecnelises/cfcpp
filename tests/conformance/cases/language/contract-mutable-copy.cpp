/* cf-test
purpose = "Permit a mutable lambda to update a parameter captured by copy in a predicate."
clauses = ["expr.prim.id.unqual", "expr.prim.lambda.capture"]
mode = "run"
result = 42
years = [26]
*/
int f(int n) pre([=]() mutable { return ++n > 0; }()) { return n; }
int main() { return f(42); }
