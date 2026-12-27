/* cf-test
purpose = "An in-range floating conversion that loses precision cannot form a converted constant expression."
clauses = ["temp.arg.nontype", "expr.const", "conv.double"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
template<float Value> struct Box {};
Box<1.1> invalid; // cf-fail
