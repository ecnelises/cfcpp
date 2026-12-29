/* cf-test
purpose = "A nested function finds an intervening class even without a local alias."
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
    struct X {
      static constexpr int key = 7;
    };
    struct C {
      int read() { return X::key * 6; }
    };
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  return Y::Z::C{}.read();
}
