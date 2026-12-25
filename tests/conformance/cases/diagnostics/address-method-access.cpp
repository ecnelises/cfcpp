/* cf-test
purpose = "Access is checked on the selected member specialization."
clauses = ["over.over", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Box { template<class T> int get(T); };
int (Box::*p)(int) = &Box::get; // cf-fail
