/* cf-test
purpose = "A member alias also participates in the type of a local object."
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
    int f() {
      X x{};
      return x.v;
    }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  Y::Z z{};
  return z.f();
}
