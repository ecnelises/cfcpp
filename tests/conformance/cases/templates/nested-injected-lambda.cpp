/* cf-test
purpose = "A lambda in a member function preserves the enclosing class lookup order."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
*/
struct Data {
  static constexpr int key = 42;
  using P = int;
  int n = 42;
};
namespace outer {
template<class T> struct X {
  static constexpr int key = 1;
  using P = char;
  struct Z {
    using X = Data;
    int read() {
      auto l = []() { return X::key; };
      return l();
    }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  Y::Z item{};
  return item.read();
}
