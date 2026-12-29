/* cf-test
purpose = "A default argument may use the definition of a fixed specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int f(int k = X<int>::value) { return k; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.f();
}
