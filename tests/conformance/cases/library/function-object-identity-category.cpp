/* cf-test
purpose = "Identity returns the cv-qualified argument category and is unconditionally noexcept"
clauses = ["func.identity"]
mode = "constexpr"
*/
#include <functional>
extern const int x;
static_assert(noexcept(std::identity{}(1)));
static_assert(std::is_same_v<decltype(std::identity{}(x)), const int &>);
static_assert(std::is_same_v<decltype(std::identity{}(1)), int &&>);
