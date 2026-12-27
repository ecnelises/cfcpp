/* cf-test
purpose = "Converting an object address to void pointer is outside the allowed implicit conversions for a converted constant expression."
clauses = ["temp.arg.nontype", "expr.const", "conv.ptr"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
int object;
template<void *P> struct Box {};
Box<&object> invalid; // cf-fail
