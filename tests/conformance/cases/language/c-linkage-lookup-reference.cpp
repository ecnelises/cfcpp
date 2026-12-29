/* cf-test
purpose = "Associate a class passed by const reference with its C declaration."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
extern "C" int probe(const V &);
} // namespace a
extern "C" int probe(const a::V &x) { return x.n; }
int main() { return probe(a::V{42}); }
