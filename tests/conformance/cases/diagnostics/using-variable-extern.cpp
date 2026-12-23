/* cf-test
purpose = "A declaration cannot replace a using-declaration for a namespace variable."
clauses = ["namespace.udecl", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace a {
extern int n;
}
using a::n;
extern int n; // cf-fail
