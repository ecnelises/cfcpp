/* cf-test
purpose = "A declaration of another overload cannot authorize a new qualified definition."
clauses = ["dcl.meaning"]
mode = "diagnose"
code = "E.namespace.definition"
*/
namespace N {
int f(int);
}
int N::f(double x) { return int(x); } // cf-fail
int main() { return N::f(42.0); }
