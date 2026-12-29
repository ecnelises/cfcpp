/* cf-test
purpose = "A namespace function template cannot complete the hidden class template."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct X {
  template<class> friend struct R;
};
template<class> void R(); // cf-fail
int main() { return 42; }
