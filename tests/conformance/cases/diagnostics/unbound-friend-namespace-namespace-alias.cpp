/* cf-test
purpose = "Reject a namespace alias that reuses a hidden class template name in the same scope."
clauses = ["temp.friend", "namespace.alias"]
mode = "diagnose"
code = "E.namespace.conflict"
*/
namespace store {}
struct Grant {
  template<class> friend struct Token;
};
namespace Token = store; // cf-fail
int main() { return 42; }
