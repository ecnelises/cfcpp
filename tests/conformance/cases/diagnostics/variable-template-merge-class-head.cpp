/* cf-test
purpose = "The out-of-class template-head must match the member declaration."
clauses = ["class.static.data", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> static T v;
};
template<int N> int X::v = 42; // cf-fail
int main() { return 42; }
