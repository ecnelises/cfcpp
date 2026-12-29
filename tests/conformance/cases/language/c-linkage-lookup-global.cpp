/* cf-test
purpose = "Resolve the global definition alongside two imported declarations."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(int);
}
namespace b {
extern "C" int inspect_value(int);
}
extern "C" int inspect_value(int i) { return i; }
using a::inspect_value;
using b::inspect_value;
int main() { return inspect_value(42); }
