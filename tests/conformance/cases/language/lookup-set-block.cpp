/* cf-test
purpose = "Use the enclosing namespace of a block directive when determining the lookup level."
clauses = ["namespace.udir", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace a {
int pick(double) { return 1; }
namespace b {
int pick(int) { return 42; }
} // namespace b
int run() {
  using namespace b;
  return pick(3);
}
} // namespace a
int main() { return a::run(); }
