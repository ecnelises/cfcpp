/* cf-test
purpose = "A complete context inside a nested class also completes the outer class."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  struct Z {
    int f() { return X<int>::value; }
  };
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::Z{}.f();
}
