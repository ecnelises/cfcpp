/* cf-test
purpose = "Match a definition inside a namespace to a partial declared outside."
clauses = ["temp.spec"]
mode = "run"
result = 42
*/
int answer() { return 11; }
namespace N {
int answer() { return 42; }
template<class T> struct P {
  static constexpr int v = 0;
};
} // namespace N
using namespace N;
template<class U> struct P<U *>;
namespace N {
template<class T> struct P<T *> {
  static constexpr int v = 42;
};
} // namespace N
int main() { return N::P<int *>::v; }
