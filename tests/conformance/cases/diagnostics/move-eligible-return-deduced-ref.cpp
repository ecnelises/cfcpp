/* cf-test
purpose = "Deduce a plain reference before initializing the function result."
clauses = ["expr.prim.id.unqual"]
mode = "diagnose"
code = "E.type.reference"
years = [23, 26]
*/
auto &f(int &&a) { return a; } // cf-fail
