/* cf-test
purpose = "A grant made during instantiation cannot be followed by a union template definition."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct X {
  template<class> friend struct R;
};
X<int> x;
template<class> union R {}; // cf-fail
int main() { return 42; }
