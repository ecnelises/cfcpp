/* cf-test
purpose = "Find one external function through two using-directives."
clauses = ["namespace.udecl", "dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int probe(int);
}
namespace b {
extern "C" int probe(int n) { return n; }
} // namespace b
using namespace a;
using namespace b;
int main() { return probe(42); }
