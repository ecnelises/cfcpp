/* cf-test
purpose = "Find a viable explicit template-id when an earlier namespace supplies only non-templates."
clauses = ["namespace.qual", "namespace.udir", "temp.names"]
mode = "run"
result = 42
*/
namespace a {
int pick(double) { return 7; }
} // namespace a
namespace b {
template <class T> int pick(T n) { return n; }
} // namespace b
namespace both {
using namespace a;
using namespace b;
} // namespace both
int main() { return both::pick<int>(42); }
