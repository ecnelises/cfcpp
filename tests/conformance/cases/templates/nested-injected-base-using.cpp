/* cf-test
purpose = "A member using-declaration can select the inherited qualifier."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Data {
  static constexpr int key = 42;
  using P = int;
  int n = 42;
};
struct Root {
  struct X : Data {};
};
namespace outer {
template<class T> struct X {
  static constexpr int key = 1;
  using P = char;
  struct Z : Root {
    using Root::X;
    int read() { return X::key; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  Y::Z item{};
  return item.read();
}
