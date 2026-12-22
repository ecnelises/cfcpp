/* cf-test
purpose = "A disabled hash cannot be default constructed, copied, moved, or assigned"
clauses = ["unord.hash"]
mode = "constexpr"
*/
#include <functional>
struct X {};
template <class T>
constexpr bool disabled = !std::is_default_constructible_v<std::hash<T>> &&
                          !std::is_copy_constructible_v<std::hash<T>> &&
                          !std::is_move_constructible_v<std::hash<T>> &&
                          !std::is_copy_assignable_v<std::hash<T>> &&
                          !std::is_move_assignable_v<std::hash<T>>;
static_assert(disabled<X> && disabled<int &> && disabled<const int> &&
              disabled<void> && disabled<int[1]>);
