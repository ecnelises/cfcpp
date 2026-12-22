/* cf-test
purpose = "The enabled arithmetic specialization is nothrow invocable and the disabled one is not callable"
clauses = ["unord.hash"]
mode = "constexpr"
*/
#include <functional>
struct X {};
static_assert(!std::is_invocable_v<std::hash<X>, const X &>);
static_assert(std::is_nothrow_invocable_v<std::hash<bool>, bool>);
