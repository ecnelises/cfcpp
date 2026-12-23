/* cf-test
purpose = "Preserve the ordinary lookup of a nearer type alias."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct Tag {};
namespace N {
using Tag = int;
int f() { return Tag(42); }
} // namespace N
int main() { return N::f(); }
