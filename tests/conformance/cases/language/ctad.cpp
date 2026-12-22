/* cf-test
purpose = "Deducing a class template specialization uses its constructor parameter list."
clauses = ["dcl.type.class.deduct"]
mode = "constexpr"
*/
template<class T> struct Box {
    T value;
    constexpr Box(T x) : value(x) {}
};
constexpr Box box(42);
static_assert(box.value == 42);
