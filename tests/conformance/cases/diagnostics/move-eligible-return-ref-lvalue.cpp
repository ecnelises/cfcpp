/* cf-test
purpose = "Reject binding an eligible xvalue to an lvalue reference."
clauses = ["expr.prim.id.unqual"]
mode = "diagnose"
code = "E.type.reference"
years = [23, 26]
*/
int &f(int &&a) { return a; } // cf-fail
