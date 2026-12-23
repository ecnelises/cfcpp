/* cf-test
purpose = "Combine overloads from inline namespaces for a block using-declaration."
clauses = ["namespace.udecl", "namespace.qual", "namespace.def"]
mode = "run"
result = 42
*/
namespace x {
inline namespace a {
int pick(float) { return 20; }
} // namespace a
inline namespace b {
int pick(double) { return 22; }
} // namespace b
} // namespace x
int main() {
  using x::pick;
  return pick(1.0f) + pick(1.0);
}
