/* cf-test
purpose = "Qualified namespace lookup stops at a direct declaration and resolves each qualifier in turn"
clauses = ["namespace.udir", "basic.lookup.qual"]
mode = "run"
result = 42
*/
namespace A { namespace M { int n = 0; } }
namespace B {
using namespace A;
namespace M { int n = 42; }
}
using namespace B::M;
int main() { return n; }
