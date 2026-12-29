/* cf-test
purpose = "A template parameter hiding a namespace is looked up as a dependent type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
struct Outer {
  struct X {
    static constexpr int q = 42;
  };
};
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  template<class NS> int f() { return NS::X::q; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.f<Outer>();
}
