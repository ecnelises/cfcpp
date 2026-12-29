/* cf-test
purpose = "Default function arguments on member templates have complete-class context in all three editions."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<int V = 40> static int f(int n = X<int>::q) { return n; }
};
} // namespace N
int main() { return N::X<char>::f(); }
