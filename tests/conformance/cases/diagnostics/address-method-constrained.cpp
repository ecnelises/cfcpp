/* cf-test
purpose = "Unsatisfied constraints eliminate a member specialization before selection."
clauses = ["over.over", "temp.constr.order"]
mode = "diagnose"
code = "E.member.address"
*/
struct Box {
  template<class T> requires (sizeof(T) > 1)
  int get(T);
};
int (Box::*p)(char) = &Box::get; // cf-fail
