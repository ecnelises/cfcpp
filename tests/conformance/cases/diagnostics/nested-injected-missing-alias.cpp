/* cf-test
purpose = "A qualifier bound through an alias cannot fall back to the outer injected name."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Data {
  static constexpr int key = 42;
  using P = int;
  int n = 42;
};
struct Empty {};
namespace outer {
template<class T> struct X {
  static constexpr int key = 1;
  using P = char;
  struct Z {
    using X = Empty;
    int read() {
      return X::key; // cf-fail
    }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  Y::Z item{};
  return item.read();
}
