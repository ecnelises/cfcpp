/* cf-test
purpose = "Stop a qualified search at a declaration in a nominated namespace."
clauses = ["namespace.qual", "namespace.udir"]
mode = "run"
result = 42
*/
namespace a {
int run(int) { return 0; }
} // namespace a
namespace b {
using namespace a;
int run(long) { return 42; }
} // namespace b
namespace c {
using namespace b;
}
int main() { return c::run(3); }
