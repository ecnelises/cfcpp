/* cf-test
purpose = "An ordinary function cannot bind the name of the hidden class template."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
int F(); // cf-fail
int main() { return 42; }
