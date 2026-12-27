/* cf-test
purpose = "Only a floating operand can undergo an implicit floating conversion for a scalar constant template argument."
clauses = ["temp.arg.nontype", "expr.const", "conv.fpint"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
template<double Value> struct Box {};
Box<42> invalid; // cf-fail
