/* cf-test
purpose = "A constructor parameter can take its default from another specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int n;
  X(int k = X<int>::value) : n(k) {}
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.n;
}
