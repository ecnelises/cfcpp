/* cf-test
purpose = "Detect an ambiguous namespace before resolving the following qualified member"
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace A { namespace M { int n; } }
namespace B { namespace M { int n; } }
using namespace A;
using namespace B;
int f() { return M::n; } // cf-fail
