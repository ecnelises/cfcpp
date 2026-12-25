/* cf-test
purpose = "An lvalue-qualified target cannot select an rvalue-qualified member."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box { template<class T> int get(T) &&; };
int (Box::*p)(int) & = &Box::get; // cf-fail
