/* cf-test
purpose = "A null member pointer conversion in a converted constant expression requires nullptr_t."
clauses = ["temp.arg.nontype", "expr.const", "conv.mem"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
struct Row { int member; };
template<int Row::*P> struct Box {};
Box<0> invalid; // cf-fail
