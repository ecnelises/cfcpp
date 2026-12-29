/* cf-test
purpose = "Combine a block using-declaration with the associated namespace."
clauses = ["namespace.udecl"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V);
} // namespace a
extern "C" int probe(a::V x) { return x.n; }
int main() {
  using a::probe;
  return probe(a::V{42});
}
