/* cf-test
purpose = "The default member initializer continues beyond a lambda body."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int n = []() { return 1; }() + X<int>::value - 1;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.n;
}
