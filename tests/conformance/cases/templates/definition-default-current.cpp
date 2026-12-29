/* cf-test
purpose = "A type alias already declared in the current instantiation can supply a dependent default."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = typename X<T>::P> static int f() { return sizeof(U) + 41; }
};
} // namespace N
int main() { return N::X<char>::f(); }
