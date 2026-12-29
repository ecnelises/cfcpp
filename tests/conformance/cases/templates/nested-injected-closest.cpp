/* cf-test
purpose = "The nearest of several intervening class aliases wins."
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
    struct C {
      using X = Data;
      int read() { return X::key; }
    };
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  return Y::Z::C{}.read();
}
