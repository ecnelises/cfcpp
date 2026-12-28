/* cf-test
purpose = "Keep the false exception condition read from a dependent class member."
clauses = ["except.spec", "temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(T) noexcept(T::ready);
struct A {
  static constexpr bool ready = false;
};
static_assert(!noexcept(f(A{})));
int get() { return f(A{}); }
template<class U> int f(U n) noexcept(U::ready) { return 42; }
int main() { return get(); }
