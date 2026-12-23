/* cf-test
purpose = "A reverse static member pointer conversion cannot cross a virtual base."
clauses = ["expr.static.cast","class.mi"]
mode = "diagnose"
code = "E.member.conversion"
*/
struct V {
  int n;
};
struct A : virtual V {
  int i;
};
int V::*p = static_cast<int V::*>(&A::i); // cf-fail
