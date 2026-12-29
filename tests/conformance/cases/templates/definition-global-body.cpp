/* cf-test
purpose = "A global qualifier preserves a specialization in a local alias declaration."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  static int f() {
    using A = typename ::NS::X<int>::P;
    return 38 + sizeof(A);
  }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::f();
}
