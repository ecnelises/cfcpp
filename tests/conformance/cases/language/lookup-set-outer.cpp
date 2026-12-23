/* cf-test
purpose = "Merge a direct declaration with a nominated namespace at their common ancestor."
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace a {
int pick(int) { return 42; }
} // namespace a
int pick(double) { return 1; }
using namespace a;
int main() { return pick(0); }
