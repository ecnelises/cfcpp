/* cf-test
purpose = "A template-id with the original parameter retains access to the injected type."
clauses = ["temp.local", "temp.inst", "temp.res", "class.mem"]
mode = "run"
result = 42
*/
namespace NS {
template<class T> struct X {
  using P = T;
  static constexpr int value = 38 + sizeof(T);
  using A = typename X<T>::P;
};
} // namespace NS
int main() {
  using Y = NS::X<char>;
  return sizeof(Y::A) + 41;
}
