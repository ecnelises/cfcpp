/* cf-test
purpose = "A static member template cannot match a pointer-to-member target."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box { template<class T> static int get(T); };
int (Box::*p)(int) = &Box::get; // cf-fail
