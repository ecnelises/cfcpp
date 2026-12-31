/* cf-test
purpose = "Keep a namespace member distinct from a globally qualified object."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace N {
extern int n;
}
int ::n = 42; // cf-fail
int main() { return n; }
