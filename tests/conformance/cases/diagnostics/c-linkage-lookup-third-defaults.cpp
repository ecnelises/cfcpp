/* cf-test
purpose = "Diagnose the conflict between the first and third viable introductions."
clauses = ["over.match.best"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
namespace a {
extern "C" int inspect_value(long, int = 7);
}
namespace b {
extern "C" int inspect_value(long x, int y) { return x + y; }
} // namespace b
using a::inspect_value;
using b::inspect_value;
namespace c {
extern "C" int inspect_value(long, int = 4);
}
using c::inspect_value;
int main() { return inspect_value(35L); } // cf-fail
