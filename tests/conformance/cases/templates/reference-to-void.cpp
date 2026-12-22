/* cf-test
purpose = "An explicit argument that would form a reference to void removes only that candidate"
clauses = ["temp.deduct","dcl.ref"]
mode = "constexpr"
*/
template <class T> constexpr int pick(T &&) { return 0; }
template <class T, class U> constexpr int pick(U) { return 42; }
static_assert(pick<void>(1) == 42);
