/* cf-test
purpose = "A pointer to a base member cannot implicitly change its owner in a converted constant expression."
clauses = ["temp.arg.nontype", "expr.const", "conv.mem"]
mode = "diagnose"
code = "E.type.constant-conversion"
*/
struct Base { int member; };
struct Derived : Base {};
template<int Derived::*P> struct Box {};
Box<&Base::member> invalid; // cf-fail
