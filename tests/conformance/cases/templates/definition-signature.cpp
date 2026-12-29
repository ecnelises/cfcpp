/* cf-test
purpose = "An incomplete specialization can be named in a function parameter and result."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  X<int> make();
  int f(X<int>);
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y) + 41;
}
