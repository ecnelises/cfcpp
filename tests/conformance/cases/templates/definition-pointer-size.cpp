/* cf-test
purpose = "Measure a pointer without requiring a complete pointed-to class."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int n[sizeof(X<int> *)];
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y) == sizeof(void *) * sizeof(int) ? 42 : 0;
}
