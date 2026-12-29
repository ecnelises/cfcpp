/* cf-test
purpose = "A nested class initializer can use a specialization of the enclosing class template."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  struct Z {
    int n = X<int>::value;
  };
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::Z{}.n;
}
