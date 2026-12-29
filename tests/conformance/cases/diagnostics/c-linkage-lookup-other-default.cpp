/* cf-test
purpose = "Do not borrow a default from a different namespace by qualification."
clauses = ["dcl.fct.default"]
mode = "diagnose"
code = "E.overload.none"
*/
namespace a {
extern "C" int inspect_value(int);
}
namespace b {
extern "C" int inspect_value(int n = 42) { return n; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() { return a::inspect_value(); } // cf-fail
