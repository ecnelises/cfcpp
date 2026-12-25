/* cf-test
purpose = "Two viable member templates with incomparable constraints leave an ambiguous address."
clauses = ["over.over", "temp.constr.order", "temp.func.order"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box {
  template<class T> requires (sizeof(T) > 1) int get(T);
  template<class T> requires (sizeof(T) < 16) int get(T);
};
int (Box::*p)(int) = &Box::get; // cf-fail
