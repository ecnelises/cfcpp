/* cf-test
purpose = "A reference capture in a nested lambda retains the const view of the outer parameter."
clauses = ["expr.prim.id.unqual", "expr.prim.lambda.capture"]
mode = "diagnose"
code = "E.type.modify"
years = [26]
*/
void f(int &n) pre([&n] { return ++n; }()); // cf-fail
