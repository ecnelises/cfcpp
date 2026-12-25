/* cf-test
purpose = "An implicit-object specialization cannot form an ordinary function pointer."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "diagnose"
code = "E.overload.address"
*/
struct Box { template<class T> int get(T); };
int (*p)(int) = &Box::get; // cf-fail
