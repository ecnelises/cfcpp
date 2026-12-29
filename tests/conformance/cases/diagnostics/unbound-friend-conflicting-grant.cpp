/* cf-test
purpose = "A second class cannot introduce an incompatible template under the same name."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
struct B {
  template<int> friend struct F; // cf-fail
};
int main() { return 42; }
