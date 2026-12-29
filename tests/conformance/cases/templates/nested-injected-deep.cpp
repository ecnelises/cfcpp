/* cf-test
purpose = "Search intervening class scopes when resolving a nested qualifier."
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
    struct Inner {
      int f() { return X::q; }
    };
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  return Y::Z::Inner{}.f();
}
