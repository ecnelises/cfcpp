/* cf-test
purpose = "Pass trailing ellipsis arguments through one C function."
clauses = ["dcl.link"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(int, ...);
}
namespace b {
extern "C" int inspect_value(int n, ...) { return n; }
} // namespace b
using a::inspect_value;
using b::inspect_value;

int main() { return inspect_value(42, 6, 7); }
