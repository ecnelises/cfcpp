/* cf-test
purpose = "Reject an unknown namespace target"
clauses = ["namespace.alias"]
mode = "diagnose"
code = "E.namespace.target"
*/
namespace z = no_such; // cf-fail
int main() { return 0; }
