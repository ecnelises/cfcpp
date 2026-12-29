/* cf-test
purpose = "Resolve the call after substituting a dependent class argument."
clauses = ["basic.lookup.argdep", "temp.dep.candidate"]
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
template<class T> int dispatch(T t) { return probe(t); }
int main() { return dispatch(a::V{42}); }
