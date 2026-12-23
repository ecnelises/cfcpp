/* cf-test
purpose = "A null pointer value of type nullptr_t is not an integer operand."
clauses = ["expr.reinterpret.cast"]
mode = "diagnose"
code = "E.cast.reinterpret"
*/
auto p = reinterpret_cast<void *>(nullptr); // cf-fail
