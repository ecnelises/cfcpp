/* cf-test
purpose = "A leading scope operator bypasses both injected names."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Item {};
struct X {
  static constexpr int q = 42;
};
namespace outer {
template<class T> struct X {
  static constexpr int q = 1;
  struct Z {
    int f() { return ::X::q; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  Y::Z z{};
  return z.f();
}
