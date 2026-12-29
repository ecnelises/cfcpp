/* cf-test
purpose = "An explicitly supplied specialization bypasses a member alias."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "run"
result = 42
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
    int read() { return ::outer::X<T>::key + 41; }
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  Y::Z item{};
  return item.read();
}
