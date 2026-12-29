/* cf-test
purpose = "A nested class can hide a namespace in a qualified name."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  struct NS {
    struct X {
      static constexpr int q = 42;
    };
  };
  using A = typename NS::X;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::A::q;
}
