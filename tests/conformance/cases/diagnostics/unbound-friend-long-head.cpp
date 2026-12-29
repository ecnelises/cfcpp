/* cf-test
purpose = "The first visible definition cannot add a parameter to an instantiated friend."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class> friend struct R;
};
X<int> x;
template<class, class> struct R {}; // cf-fail
int main() { return 42; }
