/* cf-test
purpose = "A trailing constraint on a static function does not change its body context."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  static int f()
    requires(sizeof(T) == 1)
  {
    return X<int>::value;
  }
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return Y::f();
}
