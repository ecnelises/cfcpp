/* cf-test
purpose = "A qualified specialization can inherit a nested type and a static constant through dependent bases."
clauses = ["class.member.lookup","temp.expl.spec"]
mode = "constexpr"
*/
#include <type_traits>
namespace n { template<class T> struct Id; }
template<> struct n::Id<int> : std::integral_constant<int, 42> {};
struct Child : n::Id<int> {};
static_assert(std::is_same_v<Child::value_type, int>);
static_assert(Child::value == 42);
