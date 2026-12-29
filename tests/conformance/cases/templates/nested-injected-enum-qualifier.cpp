/* cf-test
purpose = "An enumerator is ignored in type-only lookup for a qualifier."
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
    enum { X = 42 };
    int read() { return X::key + 41; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  Y::Z item{};
  return item.read();
}
