/* cf-test
purpose = "Potentially throwing moves prefer a const copy when available, otherwise moving is required."
clauses = ["forward","meta.unary.prop"]
mode = "constexpr"
*/
#include <utility>
#include <type_traits>
struct Copyable {
  Copyable(const Copyable&) noexcept;
  Copyable(Copyable&&);
};
struct MoveOnly {
  MoveOnly(const MoveOnly&)=delete;
  MoveOnly(MoveOnly&&);
};
static_assert(!std::is_nothrow_move_constructible_v<Copyable>);
static_assert(std::is_nothrow_copy_constructible_v<Copyable>);
static_assert(!std::is_copy_constructible_v<MoveOnly>);
static_assert(std::is_same_v<decltype(std::move_if_noexcept(std::declval<Copyable&>())),const Copyable&>);
static_assert(std::is_same_v<decltype(std::move_if_noexcept(std::declval<MoveOnly&>())),MoveOnly&&>);
