/* cf-test
purpose = "An enum cannot be declared in place of an introduced class template."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
enum F : int {}; // cf-fail
int main() { return 42; }
