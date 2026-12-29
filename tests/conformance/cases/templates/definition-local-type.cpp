/* cf-test
purpose = "A local declaration in a function body can look up a member of a fixed specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int f() {
    typename X<int>::P n = 42;
    return n;
  }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.f();
}
