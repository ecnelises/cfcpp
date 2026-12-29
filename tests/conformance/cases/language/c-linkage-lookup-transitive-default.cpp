/* cf-test
purpose = "Do not count one default twice through a transitive using-declaration."
clauses = ["dcl.fct.default"]
mode = "run"
result = 42
*/
namespace a {
extern "C" int inspect_value(long, int = 7);
}
namespace b {
extern "C" int inspect_value(long x, int y) { return x + y; }
} // namespace b
namespace view {
using a::inspect_value;
using b::inspect_value;
} // namespace view
using a::inspect_value;
using view::inspect_value;

int main() { return inspect_value(35L); }
