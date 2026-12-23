/* cf-test
purpose = "Two using-declarations cannot introduce distinct variables with the same name."
clauses = ["namespace.udecl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace a {
int n;
}
namespace b {
int n;
}
using a::n;
using b::n; // cf-fail
