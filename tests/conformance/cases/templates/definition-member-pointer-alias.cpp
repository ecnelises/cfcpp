/* cf-test
purpose = "An alias can name a member pointer to the incomplete specialization."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  using Member = int X<int>::*;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y::Member) > 0 ? 42 : 0;
}
