/* cf-test
purpose = "A using-directive cannot choose among distinct namespaces found at the same level"
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace A { namespace M {} }
namespace M {}
using namespace A;
using namespace M; // cf-fail
