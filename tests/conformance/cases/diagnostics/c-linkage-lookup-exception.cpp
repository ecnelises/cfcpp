/* cf-test
purpose = "Reject mismatched exception specifications for the same C name."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.linkage.conflict"
*/
namespace a {
extern "C" int inspect_value(int) noexcept;
}
namespace b {
extern "C" int inspect_value(int n) { return n; } // cf-fail
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() { return inspect_value(42); }
