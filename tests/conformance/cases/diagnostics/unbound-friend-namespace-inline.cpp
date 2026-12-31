/* cf-test
purpose = "Retain the hidden template in a reopened inline namespace."
clauses = ["temp.friend", "namespace.def"]
mode = "diagnose"
code = "E.template.redecl"
*/
namespace api {
inline namespace v1 {
struct Grant {
  template<class> friend struct Token;
};
} // namespace v1
} // namespace api
namespace api::v1::Token {} // cf-fail
int main() { return 42; }
