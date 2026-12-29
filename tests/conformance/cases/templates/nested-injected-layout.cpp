/* cf-test
purpose = "A nested record hides the enclosing injected name in a field declaration."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Item {};
namespace outer {
template<class T> struct X {
  static constexpr int q = 1;
  struct Z {
    struct X {
      int v = 42;
    };
    X x;
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  Y::Z z{};
  return sizeof(z.x) == sizeof(int) ? 42 : 0;
}
