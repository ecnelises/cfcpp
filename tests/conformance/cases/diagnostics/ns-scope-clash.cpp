/* cf-test
purpose = "Do not rebind an alias to a different namespace"
clauses = ["namespace.alias"]
mode = "diagnose"
code = "E.namespace.conflict"
*/
namespace a {}
namespace b {}
namespace z = a;
namespace z = b; // cf-fail
int main() { return 0; }
