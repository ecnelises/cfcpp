/* cf-test
purpose = "Follow a namespace alias in the qualifier."
clauses = ["dcl.meaning", "namespace.alias"]
mode = "run"
result = 42
*/
namespace N {
struct T {
  int n;
};
int f(T);
} // namespace N
namespace M = N;
int M::f(T x) { return x.n; }
int main() { return N::f({42}); }
