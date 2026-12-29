/* cf-test
purpose = "A variable template cannot be redeclared as a class template friend."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class> int F;
struct S {
  template<class> friend struct F; // cf-fail
};
int main() { return 42; }
