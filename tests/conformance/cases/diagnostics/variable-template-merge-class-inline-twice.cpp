/* cf-test
purpose = "An in-class inline definition cannot be defined again outside the class."
clauses = ["class.static.data", "basic.def.odr"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> inline static T v;
};
template<class U> U X::v = 42; // cf-fail
int main() { return 42; }
