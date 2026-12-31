/* cf-test
purpose = "Diagnose a namespace definition conflicting with a hidden class template in the same namespace."
clauses = ["temp.friend", "namespace.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace api {
struct Grant {
  template<class> friend struct Token;
};
namespace Token {} // cf-fail
} // namespace api
int main() { return 42; }
