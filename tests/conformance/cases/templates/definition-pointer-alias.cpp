/* cf-test
purpose = "Chained aliases can name the incomplete type behind a pointer."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  using R = X<int>;
  using S = R;
  S *p = nullptr;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y{}.p ? 0 : 42;
}
