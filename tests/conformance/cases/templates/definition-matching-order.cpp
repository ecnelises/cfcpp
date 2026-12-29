/* cf-test
purpose = "Order matching partial specializations when checking a fixed member qualifier."
clauses = ["temp.local", "temp.inst", "temp.res", "temp.spec"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X;
template<class T> struct X<T *> {
  using P = char;
};
template<class T> struct X<T **> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  using R = typename X<int **>::P;
};
} // namespace N
int main() { return sizeof(N::X<char>::R) + 38; }
