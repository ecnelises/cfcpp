/* cf-test
purpose = "A reference declaration need not instantiate its referent."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  X<int> &ref;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y) == sizeof(void *) ? 42 : 0;
}
