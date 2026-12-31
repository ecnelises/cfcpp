/* cf-test
purpose = "Reject an object definition in a non-enclosing namespace."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
extern int n;
namespace N {
int ::n = 42; // cf-fail
}
int main() { return n; }
