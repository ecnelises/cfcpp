/* cf-test
purpose = "A non-const pointer cannot select a const member specialization."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box { template<class T> int get(T) const; };
int (Box::*p)(int) = &Box::get; // cf-fail
