/* cf-test
purpose = "An outer global is const even in a nested lambda body."
clauses = ["expr.prim.id.unqual"]
mode = "diagnose"
code = "E.type.modify"
years = [26]
*/
int g;
void f() pre([] { return ++g; }()); // cf-fail
