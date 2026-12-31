/* cf-test
purpose = "Diagnose an ordinary namespace conflict after the friend template has been defined."
clauses = ["temp.friend", "namespace.def"]
mode = "diagnose"
code = "E.namespace.conflict"
*/
struct Grant {
  template<class> friend struct Token;
};
template<class T> struct Token {};
namespace Token {} // cf-fail
int main() { return 42; }
