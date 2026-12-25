/* cf-test
purpose = "A namespace and aliases for the same target form one lookup result"
clauses = ["namespace.udir", "namespace.alias"]
mode = "run"
result = 42
*/
namespace origin { int n = 42; }
namespace A { namespace view = origin; }
namespace B { namespace view = ::origin; }
namespace C {
using namespace A;
using namespace B;
using namespace view;
}
int main() { return C::n; }
