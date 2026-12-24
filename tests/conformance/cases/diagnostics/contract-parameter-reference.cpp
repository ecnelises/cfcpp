/* cf-test
purpose = "References into an outer scope denote const objects within a predicate."
clauses = ["expr.prim.id.unqual"]
mode = "diagnose"
code = "E.type.modify"
years = [26]
*/
void f(int &i) pre(++i); // cf-fail
