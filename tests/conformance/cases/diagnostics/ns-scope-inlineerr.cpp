/* cf-test
purpose = "A namespace cannot become inline after its initial definition"
clauses = ["namespace.def"]
mode = "diagnose"
code = "E.namespace.inline"
*/
namespace A {}
inline namespace A {} // cf-fail
int main() { return 0; }
