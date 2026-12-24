/* cf-test
purpose = "An lvalue operand cannot initialize an rvalue reference in C++20."
clauses = ["expr.prim.id.unqual", "class.copy.elision"]
mode = "diagnose"
code = "E.type.reference"
years = [20]
*/
int &&f(int &&a) { return a; } // cf-fail
