/* cf-test
purpose = "Reject C linkage shared by a variable and a function."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace a {
extern "C" int probe;
}
namespace b {
extern "C" int probe(int n) { return n; } // cf-fail
} // namespace b
using a::probe;
using b::probe;
int main() { return 42; }
