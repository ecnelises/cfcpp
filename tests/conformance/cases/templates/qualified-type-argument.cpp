/* cf-test
purpose = "Qualified and pointer type template arguments exclude value parameter candidates"
clauses = ["temp.deduct"]
mode = "constexpr"
*/
namespace api {
struct Word {};
} // namespace api
template <int I> constexpr int pick() { return I; }
template <class T> constexpr int pick() { return 42; }
static_assert(pick<api::Word>() == 42);
static_assert(pick<const char *>() == 42);
static_assert(pick<int(7)>() == 7);
