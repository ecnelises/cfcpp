/* cf-test
purpose = "A result and argument that deduce different types for the same parameter prevent selection."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box { template<class T> T get(T); };
int (Box::*p)(long) = &Box::get; // cf-fail
