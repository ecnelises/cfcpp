/* cf-test
purpose = "A data member pointer can name an incomplete specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  int n = 42;
  int X<int>::*ptr = nullptr;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y::ptr) > 0 ? Y{}.n : 0;
}
