/* cf-test
purpose = "A namespace variable cannot reuse the hidden template name."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
int F; // cf-fail
int main() { return 42; }
