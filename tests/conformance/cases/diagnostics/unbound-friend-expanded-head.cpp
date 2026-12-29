/* cf-test
purpose = "A later pack conflicts with the single parameter of an instantiated grant."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class> friend struct R;
};
X<int> x;
template<class...> struct R {}; // cf-fail
int main() { return 42; }
