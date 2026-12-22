/* cf-test
purpose = "The trailing requires-clause on a class template member determines whether it participates in overload resolution."
clauses = ["temp.constr.decl"]
mode = "constexpr"
*/
template<class T> struct Box {
    constexpr int read() const requires (sizeof(T) > 1) { return 42; }
    constexpr int read() const requires (sizeof(T) == 1) { return 3; }
};
static_assert(Box<int>{}.read() == 42 && Box<char>{}.read() == 3);
