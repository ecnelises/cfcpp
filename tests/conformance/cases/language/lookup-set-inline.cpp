/* cf-test
purpose = "Include inline namespace overloads alongside a direct declaration."
clauses = ["namespace.def", "namespace.qual"]
mode = "run"
result = 42
*/
namespace x {
int select(double) { return 1; }
inline namespace a {
inline namespace b {
int select(int) { return 42; }
} // namespace b
} // namespace a
} // namespace x
int main() { return x::select(2); }
