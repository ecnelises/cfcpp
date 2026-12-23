/* cf-test
purpose = "Stop before a sibling namespace when the nearer namespace has a declaration."
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace b {
int pick(int) { return 1; }
} // namespace b
namespace a {
using namespace b;
int pick(double) { return 42; }
int run() { return pick(4); }
} // namespace a
int main() { return a::run(); }
