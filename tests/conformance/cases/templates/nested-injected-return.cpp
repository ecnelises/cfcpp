/* cf-test
purpose = "A function return type and its body select the same nested record."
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
    X f() { return X{}; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Item>;
  Y::Z z{};
  return z.f().v;
}
