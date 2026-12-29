/* cf-test
purpose = "Reject the best match with repeated defaults despite a worse viable alternative."
clauses = ["over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
extern "C" int inspect_value(long, int = 7);
}
namespace b {
extern "C" int inspect_value(long x, int y = 12) { return x + y; }
} // namespace b
using a::inspect_value;
using b::inspect_value;
int inspect_value(int n) { return 42; }
int main() { return inspect_value(35L); } // cf-fail
