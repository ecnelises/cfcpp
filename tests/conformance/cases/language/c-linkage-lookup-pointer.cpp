/* cf-test
purpose = "Find the global definition through the namespace of a pointee."
clauses = ["basic.lookup.argdep"]
mode = "run"
result = 42
*/
struct V {
  int n;
};
extern "C" int probe(V *v) { return v->n; }
namespace lib {
extern "C" int probe(V *);
int run(V *v) { return probe(v); }
} // namespace lib
int main() {
  V v{42};
  return lib::run(&v);
}
