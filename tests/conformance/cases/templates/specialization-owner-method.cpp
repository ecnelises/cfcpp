/* cf-test
purpose = "Define a member of a partial specialization found through a directive."
clauses = ["temp.spec", "temp.mem"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
using namespace N;
template<class U> struct P<U *> {
  static int f();
};
template<class W> int P<W *>::f() { return 42; }
int main() { return N::P<void *>::f(); }
