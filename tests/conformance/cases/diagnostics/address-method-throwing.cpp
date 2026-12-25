/* cf-test
purpose = "A potentially throwing member cannot match a non-throwing target."
clauses = ["over.over", "temp.deduct.funcaddr", "conv.fctptr"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box { template<class T> int get(T); };
int (Box::*p)(int) noexcept = &Box::get; // cf-fail
