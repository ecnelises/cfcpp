/* cf-test
purpose = "Do not qualify a nested namespace definition through an alias"
clauses = ["namespace.alias"]
mode = "diagnose"
code = "E.namespace.conflict"
*/
namespace A {}
namespace Q = A;
namespace Q::N {} // cf-fail
int main() { return 0; }
