/* cf-test
purpose = "Preserve namespace lookup inside an imported class pattern."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
using N::P;
template<class T> struct P<T *> {
  static int f() { return answer(); }
};
int main() { return N::P<void *>::f(); }
