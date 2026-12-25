/* cf-test
purpose = "A pointer to member requires an explicit address-of applied to a qualified-id."
clauses = ["over.over", "expr.unary.op"]
mode = "diagnose"
code = "E.overload.address"
*/
struct Box { template<class T> int get(T); };
int (Box::*p)(int) = Box::get; // cf-fail
