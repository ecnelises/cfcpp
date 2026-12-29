/* cf-test
purpose = "An earlier static member of the current instantiation can supply a dependent default."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<int V = X<T>::q> static int f() { return V; }
};
} // namespace N
int main() { return N::X<char>::f(); }
