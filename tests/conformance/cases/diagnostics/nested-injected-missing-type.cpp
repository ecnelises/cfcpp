/* cf-test
purpose = "Missing nested type lookup stops at the selected class."
clauses = ["temp.local", "class.member.lookup", "basic.lookup.unqual", "basic.lookup.qual"]
mode = "diagnose"
code = "E.lookup.type"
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
    using R = typename X::P; // cf-fail
  };
};
} // namespace outer
int main() {
  using Y = outer::X<Data>;
  return sizeof(Y::Z::R) + 41;
}
