/* cf-test
purpose = "Reject a using-declaration for an unrelated object."
clauses = ["dcl.link"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
namespace a {
extern "C" int inspect_value;
}
namespace b {
int inspect_value = 42;
}
using a::inspect_value;
using b::inspect_value; // cf-fail

int main() { return 42; }
