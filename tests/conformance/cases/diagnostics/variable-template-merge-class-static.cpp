/* cf-test
purpose = "Do not repeat static on a qualified member definition."
clauses = ["class.static.data", "dcl.stc"]
mode = "diagnose"
code = "E.member.definition"
*/
struct X {
  template<class T> static T v;
};
template<class T> static T X::v = 42; // cf-fail
int main() { return 42; }
