/* cf-test
purpose = "A definition cannot change the dependent declared type."
clauses = ["class.static.data", "temp.mem"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class T> static T v;
};
template<class U> U *X::v = nullptr; // cf-fail
int main() { return 42; }
