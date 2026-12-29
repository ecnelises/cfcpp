/* cf-test
purpose = "Reject a conflicting object type across C declarations."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace a {
extern "C" int inspect_value;
}
namespace b {
extern "C" {
long inspect_value = 42; // cf-fail
}
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() { return 42; }
