/* cf-test
purpose = "Use every inline overload in a qualified using-declaration."
clauses = ["namespace.udecl", "namespace.qual", "namespace.def"]
mode = "run"
result = 42
*/
namespace x {
int pick(double) { return 20; }
inline namespace y {
int pick(int) { return 22; }
} // namespace y
} // namespace x
namespace z {
using x::pick;
}
int main() { return z::pick(1.0) + z::pick(1); }
