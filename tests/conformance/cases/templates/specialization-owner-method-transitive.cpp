/* cf-test
purpose = "Find the specializing class through a chain of namespace directives."
clauses = ["temp.spec", "temp.mem"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
namespace B {
using namespace N;
}
using namespace B;
template<class U> struct P<U *> {
  static int f();
};
template<class W> int P<W *>::f() { return 42; }
int main() { return N::P<void *>::f(); }
