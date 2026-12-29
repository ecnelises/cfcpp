/* cf-test
purpose = "Resolve a nested qualifier while checking a class assertion."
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
    struct X : Data {};
    static_assert(X::key == 42);
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  return 42;
}
