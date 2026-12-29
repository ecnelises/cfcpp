/* cf-test
purpose = "The complete-class rule also applies to static member exception specifications."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  static int f() noexcept(X<int>::value == 42) { return 42; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return noexcept(Y::f()) ? Y::f() : 0;
}
