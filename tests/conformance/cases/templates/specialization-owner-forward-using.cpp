/* cf-test
purpose = "Match a forward specialization declared through a using-declaration."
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
using N::P;
template<class U> struct P<U *>;
namespace N {
template<class T> struct P<T *> {
  static constexpr int v = 42;
};
} // namespace N
int main() { return N::P<int *>::v; }
