/* cf-test
purpose = "Keep namespace functions with C++ linkage distinct."
clauses = ["namespace.udecl"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
int probe(int);
}
namespace b {
int probe(int n) { return n; }
} // namespace b
using a::probe;
using b::probe;
int main() { return probe(42); } // cf-fail
