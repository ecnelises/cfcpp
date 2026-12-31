/* cf-test
purpose = "Check the target of a nested namespace definition after reopening the enclosing namespace."
clauses = ["temp.friend", "namespace.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace api {
struct Grant {
  template<class> friend struct Token;
};
} // namespace api
namespace api::Token {} // cf-fail
int main() { return 42; }
