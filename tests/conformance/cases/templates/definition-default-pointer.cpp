/* cf-test
purpose = "Naming a pointer in a template default does not require completion."
clauses = ["temp.param", "class.mem", "temp.inst", "temp.res"]
mode = "run"
result = 42
*/
namespace N {
template<class T> struct X {
  using P = T;
  static constexpr int q = 42;
  template<class U = X<int> *> static int f() {
    return sizeof(U) == sizeof(void *) ? 42 : 1;
  }
};
} // namespace N
int main() { return N::X<char>::f(); }
