/* cf-test
purpose = "Find a namespace constant and an earlier qualified enumerator."
clauses = ["dcl.enum", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace N {
constexpr int x = 41;
enum E : int;
} // namespace N
enum N::E : int { v = x, w = N::v + 1 };
int main() { return N::w; }
