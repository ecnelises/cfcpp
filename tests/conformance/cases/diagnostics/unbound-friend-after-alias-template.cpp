/* cf-test
purpose = "A visible alias template is not a candidate for a class template friend."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class> using F = int;
struct S {
  template<class> friend struct F; // cf-fail
};
int main() { return 42; }
