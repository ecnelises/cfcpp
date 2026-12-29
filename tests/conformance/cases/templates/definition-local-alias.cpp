/* cf-test
purpose = "A class alias for a fixed specialization does not require its definition until use."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  using R = X<int>;
  static int f() { return R::value; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::f();
}
