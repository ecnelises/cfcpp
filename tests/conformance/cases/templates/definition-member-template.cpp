/* cf-test
purpose = "Look up a fixed specialization in the body of a member template."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  template<class U> int f() { return X<int>::value; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.f<short>();
}
