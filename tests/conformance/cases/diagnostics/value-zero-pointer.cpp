/* cf-test
purpose = "An integer null pointer constant cannot use the nullptr_t exception in a converted constant expression."
clauses = ["temp.arg.nontype", "expr.const", "conv.ptr"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
template<int *P> struct Box {};
Box<0> invalid; // cf-fail
