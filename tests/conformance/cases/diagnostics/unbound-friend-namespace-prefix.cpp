/* cf-test
purpose = "Check an intermediate namespace component against a hidden template."
clauses = ["temp.friend", "namespace.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
struct Grant {
  template<class> friend struct Token;
};
namespace Token::detail {} // cf-fail
int main() { return 42; }
