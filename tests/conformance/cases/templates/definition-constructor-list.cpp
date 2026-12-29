/* cf-test
purpose = "A braced constructor initializer is part of the function body."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int n;
  X() : n{X<int>::value} {}
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.n;
}
