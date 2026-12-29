/* cf-test
purpose = "Import a namespace declaration and a definition with matching C linkage."
clauses = ["dcl.link", "namespace.udecl"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int probe(int);
}
namespace b {
extern "C" int probe(int n) { return n; }
} // namespace b
using a::probe;
using b::probe;
int main() { return probe(42); }
