/* cf-test
purpose = "An earlier explicit specialization provides a complete definition for lookup."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class> struct X;
template<> struct X<int> {
  using P = int;
};
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  using A = typename X<int>::P;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y::A) + 38;
}
