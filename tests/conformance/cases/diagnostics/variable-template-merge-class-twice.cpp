/* cf-test
purpose = "Reject two definitions of the same member template."
clauses = ["class.static.data", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> static T v;
};
template<class T> T X::v = 1;
template<class U> U X::v = 42; // cf-fail
int main() { return 42; }
