/* cf-test
purpose = "An alias cannot resolve competing namespace targets under a qualified lookup"
clauses = ["namespace.udir", "namespace.alias"]
mode = "diagnose"
code = "E.lookup.ambiguous"
*/
namespace A { namespace M {} }
namespace B { namespace M {} }
namespace C {
using namespace A;
using namespace B;
}
namespace alias = C::M; // cf-fail
