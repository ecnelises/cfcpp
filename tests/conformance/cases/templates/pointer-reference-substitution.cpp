/* cf-test
purpose = "A pointer-to-reference substitution in a return type removes just that overload"
clauses = ["temp.deduct","dcl.ptr"]
mode = "constexpr"
*/
template <class T> T *pick(int *);
template <class T> constexpr int pick(long) { return 42; }
static_assert(pick<int &>(0L) == 42);
