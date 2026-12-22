/* cf-test
purpose = "A dependent default template argument is substituted before selecting a viable overload."
clauses = ["temp.deduct","temp.param"]
mode = "constexpr"
*/
template<class T, class = typename T::key_type> constexpr int has_key(T) { return 1; }
constexpr int has_key(...) { return 0; }
struct Map { using key_type = int; };
static_assert(has_key(Map{}) == 1 && has_key(42) == 0);
