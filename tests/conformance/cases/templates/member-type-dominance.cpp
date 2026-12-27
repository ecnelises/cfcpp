/* cf-test
purpose = "Resolve dependent member types after hiding and virtual base dominance in either base order."
clauses = ["class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Root { using type = short; };
struct Left : virtual Root { using type = int; };
struct Right : virtual Root {};
struct A : Left, Right {};
struct B : Right, Left {};
struct Hidden : Root { int type; };
struct Other { using type = char; };
struct Conflict : Root, Other {};
template <class T> using Result = typename T::type;
template <class T> concept Has = requires { typename Result<T>; };
static_assert(std::is_same_v<Result<A>, int>);
static_assert(std::is_same_v<Result<B>, int>);
static_assert(!Has<Hidden>);
static_assert(!Has<Conflict>);
int main() { return Result<A>(20) + Result<B>(22); }
