/* cf-test
purpose = "A dependent exception specification deduces both potentially throwing and nonthrowing forms"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class T> struct A {};
template <class R, bool B, class... T> struct A<R(T...) noexcept(B)> {
  static constexpr bool value = B;
};
static_assert(A<void() noexcept>::value);
static_assert(!A<int(int)>::value);
int main() { return 42; }
