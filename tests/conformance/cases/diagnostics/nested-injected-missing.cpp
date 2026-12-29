/* cf-test
purpose = "A missing static member is not looked up again in the enclosing type."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.name"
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
    struct X {};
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
