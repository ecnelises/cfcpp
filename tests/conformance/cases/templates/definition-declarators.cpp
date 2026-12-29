/* cf-test
purpose = "A later declarator has its own default member initializer."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int n = 3, m{X<int>::value - 3};
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.n + Y{}.m;
}
