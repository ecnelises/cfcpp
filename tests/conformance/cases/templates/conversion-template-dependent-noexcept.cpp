/* cf-test
purpose = "Deduce a dependent exception specification from a throwing or non-throwing pointer destination before allowing a function pointer conversion."
clauses = ["temp.deduct.conv", "temp.deduct.type", "conv.fctptr"]
mode = "run"
result = 42
*/
template<class R, bool B> using Pointer = R (*)(int) noexcept(B);
int add(int n) noexcept { return n + 12; }
int read(int n) { return n + 30; }
struct Source {
  template<class R, bool B> operator Pointer<R, B>() const {
    if constexpr (B)
      return add;
    else
      return read;
  }
};
int main() {
  int (*a)(int) = Source{};
  int (*b)(int) noexcept = Source{};
  return a(0) + b(0);
}
