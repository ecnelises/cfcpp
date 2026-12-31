/* cf-test
purpose = "Reject an unqualified friend class template that would redeclare an existing namespace."
clauses = ["temp.friend", "namespace.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace Token {}
struct Grant {
  template<class> friend struct Token; // cf-fail
};
int main() { return 42; }
