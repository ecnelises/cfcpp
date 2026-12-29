/* cf-test
purpose = "A namespace definition must repeat both parameters of the introduced template."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class, class> friend struct R;
};
template<class> struct R {}; // cf-fail
int main() { return 42; }
