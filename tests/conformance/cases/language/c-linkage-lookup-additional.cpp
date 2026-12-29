/* cf-test
purpose = "Leave a non-viable C++ overload in the associated namespace."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(V);
int probe(int) { return 0; }
} // namespace a
extern "C" int probe(a::V x) { return x.n; }
int main() { return probe(a::V{42}); }
