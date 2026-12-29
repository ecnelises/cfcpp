/* cf-test
purpose = "An unqualified friend template conflicts with a namespace name in the same scope."
clauses = ["temp.friend", "class.friend"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace F {}
struct S {
  template<class> friend struct F; // cf-fail
};
int main() { return 42; }
