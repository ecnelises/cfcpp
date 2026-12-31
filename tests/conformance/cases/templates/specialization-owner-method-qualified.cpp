/* cf-test
purpose = "Preserve a qualified out-of-class definition."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
template<class U> struct N::P<U *> {
  static int f();
};
template<class W> int N::P<W *>::f() { return 42; }
int main() { return N::P<void *>::f(); }
