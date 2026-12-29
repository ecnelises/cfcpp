/* cf-test
purpose = "An explicitly qualified member identifies the inner class."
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
      static constexpr int q = 42;
    };
    int f() { return Z::X::q; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  Y::Z z{};
  return z.f();
}
