/* cf-test
purpose = "An alignment operand after the first parameter does not start a functional cast in a direct initializer."
clauses = ["dcl.align"]
mode = "diagnose"
code = "E.align.target"
*/
void f(int, alignas(8) int); // cf-fail
