/* cf-test
purpose = "A static member body can use a different specialization after the class closes."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  static int f() { return X<int>::value; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::f();
}
