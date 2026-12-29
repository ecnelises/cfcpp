/* cf-test
purpose = "A member template default function argument keeps the enclosing complete-class context."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  template<class U> int f(int i = X<int>::value) { return i; }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.f<short>();
}
