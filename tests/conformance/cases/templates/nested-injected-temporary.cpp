/* cf-test
purpose = "List-initialize the nested class even when the surrounding template has the same name."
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
    int f() { return X{}.v; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  Y::Z z{};
  return z.f();
}
