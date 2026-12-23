/* cf-test
purpose = "A member pointer conversion cannot cross a virtual base."
clauses = ["conv.mem","class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct V {
  int n;
};
struct A : virtual V {};
int A::*p = &V::n; // cf-fail
