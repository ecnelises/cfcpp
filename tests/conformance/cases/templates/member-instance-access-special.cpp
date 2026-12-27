/* cf-test
purpose = "Names used only in a specialization's declarator and exception specification are exempt from ordinary access checking."
clauses = ["temp.spec", "temp.expl.spec", "except.spec"]
mode = "run"
result = 42
*/
class Key {
  using Word = int;
  static constexpr bool safe = true;
};
struct S {
  template<class T> T f(T) noexcept { return 0; }
};
template<> Key::Word S::f<Key::Word>(Key::Word n) noexcept(Key::safe) {
  return n;
}
int main() { return S{}.f(42); }
