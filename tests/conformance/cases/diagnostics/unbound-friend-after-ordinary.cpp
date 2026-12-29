/* cf-test
purpose = "A friend template cannot reuse an ordinary class name in the same namespace."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct F {};
struct S {
  template<class> friend struct F; // cf-fail
};
int main() { return 42; }
