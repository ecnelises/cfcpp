/* cf-test
purpose = "Explicit template arguments inside a class find aliases from the enclosing class scope."
clauses = ["temp.arg.type"]
mode = "constexpr"
*/
template<class T> constexpr auto width = sizeof(T);
template<class T> struct Wrap {
    using Item = T;
    static constexpr int size = width<Item>;
};
static_assert(Wrap<short>::size == sizeof(short));
