/* cf-test
purpose = "A rejected constructor with a braced member initializer leaves the other definition and following members available."
clauses = ["temp.constr.decl","class.base.init","over.match.ctor"]
mode = "constexpr"
*/
template<bool Which> struct Pick {
    int n;
    constexpr Pick(int x) requires (Which) : n{x + 1} {}
    constexpr Pick(int x) requires (!Which) : n(x - 1) {}
    constexpr int read() const { return n; }
};
static_assert(Pick<true>(41).read() == 42);
static_assert(Pick<false>(43).read() == 42);
