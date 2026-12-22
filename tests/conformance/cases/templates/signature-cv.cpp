/* cf-test
purpose = "A plain function pattern rejects reference or cv-qualified function types"
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template <class> struct Plain {
  static constexpr bool value = false;
};
template <class R, class... A> struct Plain<R(A...)> {
  static constexpr bool value = true;
};
static_assert(Plain<void()>::value && !Plain<void() const>::value &&
              !Plain<void() &&>::value);
int main() { return 42; }
