/* cf-test
purpose = "A constrained member can use the enclosing parameters as operands in its signature and body."
clauses = ["temp.local"]
mode = "constexpr"
*/
template<class T, int N> struct Box {
  static constexpr auto get() noexcept -> int requires (N > 0) {
    const T value = N;
    return value;
  }
};
static_assert(Box<int, 42>::get() == 42);
