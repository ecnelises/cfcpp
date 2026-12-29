/* cf-test
purpose = "Find a later namespace definition at instantiation alongside an earlier global declaration."
clauses = ["basic.lookup.argdep", "temp.dep.candidate"]
mode = "run"
result = 42
*/
namespace a {
struct V {
  int n;
};
} // namespace a
extern "C" int probe(a::V);
template<class T> int dispatch(T t) { return probe(t); }
namespace a {
extern "C" int probe(V t) { return t.n; }
} // namespace a
int main() { return dispatch(a::V{42}); }
