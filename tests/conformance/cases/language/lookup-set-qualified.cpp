/* cf-test
purpose = "Search all nominated namespaces when qualified lookup finds no direct declaration."
clauses = ["namespace.qual", "namespace.udir"]
mode = "run"
result = 42
*/
namespace a {
int run(short) { return 0; }
} // namespace a
namespace b {
int run(int) { return 42; }
} // namespace b
namespace c {
using namespace a;
using namespace b;
} // namespace c
int main() { return c::run(3); }
