/* cf-test
purpose = "A non-template deduction guide can select a different specialization."
clauses = ["temp.deduct.guide","over.match.class.deduct"]
mode = "constexpr"
*/
template<class T> struct Holder {
    T value;
    constexpr Holder(T v) : value(v) {}
};
Holder(int) -> Holder<long long>;
constexpr Holder h(42);
static_assert(sizeof(h.value) == sizeof(long long) && h.value == 42);
