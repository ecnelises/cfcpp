/* cf-test
purpose = "Use the common address in a namespace-scope initializer."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value;
}
namespace b {
extern "C" {
int inspect_value = 42;
}
} // namespace b
using a::inspect_value;
using b::inspect_value;
int *p = &inspect_value;
int main() { return *p; }
