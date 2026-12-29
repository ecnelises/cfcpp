/* cf-test
purpose = "A non-inline static data member declaration permits an incomplete type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  static X<int> s;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y) + 41;
}
