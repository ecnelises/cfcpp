/* cf-test
purpose = "A type alias selects a matching earlier partial specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X;
template<class T> struct X<T *> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using A = int *;
  using R = typename X<A>::P;
};
} // namespace N
int main() { return sizeof(N::X<char>::R) + 38; }
