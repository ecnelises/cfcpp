/* cf-test
purpose = "A delegating initializer can read a fixed specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int n;
  explicit X(int k) : n(k) {}
  X() : X(X<int>::value) {}
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.n;
}
