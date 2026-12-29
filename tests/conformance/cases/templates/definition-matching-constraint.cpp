/* cf-test
purpose = "A satisfied requirement permits a prior partial specialization to be used."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X;
template<class T>
  requires(sizeof(T) > 2)
struct X<T *> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using R = typename X<int *>::P;
};
} // namespace N
int main() { return sizeof(N::X<char>::R) + 38; }
