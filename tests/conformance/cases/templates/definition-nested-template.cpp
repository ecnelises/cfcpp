/* cf-test
purpose = "A function in a member class template has the same complete outer context."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  template<class U> struct Z {
    int f() { return X<int>::value; }
  };
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::Z<float>{}.f();
}
