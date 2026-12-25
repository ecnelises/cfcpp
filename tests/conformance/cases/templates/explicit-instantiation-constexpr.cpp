/* cf-test
purpose = "An extern declaration still permits constant evaluation of an inline definition"
clauses = ["temp.explicit", "expr.const"]
mode = "constexpr"
*/
template<class T> constexpr T twice(T a) noexcept { return a + a; }
extern template int twice(int);
static_assert(twice(21) == 42);
template int twice(int) noexcept;
