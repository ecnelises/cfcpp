/* cf-test
purpose = "Associate a member definition with an imported class pattern."
clauses = ["temp.spec", "temp.mem"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
using N::P;
template<class U> struct P<U *> {
  static int f();
};
template<class W> int P<W *>::f() { return 42; }
int main() { return N::P<void *>::f(); }
