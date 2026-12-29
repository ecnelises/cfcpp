/* cf-test
purpose = "A nested class exception specification can refer to a fixed outer specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  struct Z {
    int f() noexcept(X<int>::value > 0) { return 42; }
  };
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return noexcept(Y::Z{}.f()) ? Y::Z{}.f() : 0;
}
