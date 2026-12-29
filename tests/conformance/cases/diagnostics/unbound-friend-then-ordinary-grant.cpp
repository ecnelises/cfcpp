/* cf-test
purpose = "An unbound primary cannot be granted as an ordinary class without arguments."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct S {
  template<class> friend struct F;
};
struct B {
  friend struct F; // cf-fail
};
int main() { return 42; }
