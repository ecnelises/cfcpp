/* cf-test
purpose = "A function parameter cannot declare extra alignment."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.target"
*/
void f(alignas(8) int); // cf-fail
