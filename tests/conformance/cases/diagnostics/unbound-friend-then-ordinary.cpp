/* cf-test
purpose = "An ordinary class cannot replace a hidden class template."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
struct F {}; // cf-fail
int main() { return 42; }
