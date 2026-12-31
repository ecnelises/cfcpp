/* cf-test
purpose = "Reject an identically named member of another namespace as the prior declaration."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
int i = 42;
namespace N {
int *g();
}
int * ::g() { return &i; } // cf-fail
int main() { return *g(); }
