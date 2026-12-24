/* cf-test
purpose = "Do not turn an lvalue reference into an xvalue."
clauses = ["expr.prim.id.unqual"]
mode = "diagnose"
code = "E.type.reference"
*/
int &&f(int &a) { return a; } // cf-fail
