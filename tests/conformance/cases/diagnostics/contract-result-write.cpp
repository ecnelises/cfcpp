/* cf-test
purpose = "A result binding is a const lvalue even for a returned reference."
clauses = ["expr.prim.id.unqual", "dcl.contract.res"]
mode = "diagnose"
code = "E.type.modify"
years = [26]
*/
int &f(int &n) post(r : ++r); // cf-fail
