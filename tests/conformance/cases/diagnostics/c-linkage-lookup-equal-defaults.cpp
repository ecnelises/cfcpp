/* cf-test
purpose = "Reject even textually identical defaults from distinct scopes."
clauses = ["over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
extern "C" int probe(int = 42);
}
namespace b {
extern "C" int probe(int n = 42) { return n; }
} // namespace b
using a::probe;
using b::probe;
int main() { return probe(); } // cf-fail
