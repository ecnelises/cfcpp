/* cf-test
purpose = "Find a nested alias in the class named by the nearer qualifier."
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
      using P = int;
    };
    using A = typename X::P;
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  return sizeof(Y::Z::A) + 38;
}
