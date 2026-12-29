/* cf-test
purpose = "A member alias hides an enclosing injected name in a qualified expression."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Item {
  static constexpr int q = 42;
  int v = 42;
};
namespace outer {
template<class T> struct X {
  static constexpr int q = 1;
  struct Z {
    using X = Item;
    int f() { return X::q; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  Y::Z z{};
  return z.f();
}
