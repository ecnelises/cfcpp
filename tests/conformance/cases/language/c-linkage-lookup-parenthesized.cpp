/* cf-test
purpose = "Keep parenthesized calls independent of argument-dependent lookup."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace a {
struct Type {};
extern "C" int inspect_value(Type);
} // namespace a
namespace b {
extern "C" int inspect_value(a::Type) { return 42; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() { return (inspect_value)(a::Type{}); }
