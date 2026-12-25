/* cf-test
purpose = "Both adaptors require a copyable predicate callable as a const lvalue with the iterator's arguments."
clauses = ["range.take.while.overview", "range.drop.while.overview"]
mode = "constexpr"
*/
#include <ranges>
struct Mut { bool operator()(int) { return true; } };
struct MoveOnly {
  MoveOnly() = default;
  MoveOnly(MoveOnly&&) = default;
  bool operator()(int) const { return true; }
};
struct Wrong { bool operator()(const char*) const; };
template<class F>
concept Prefix = requires(int (&a)[2], F f) { std::views::take_while(a, f); };
template<class F>
concept Suffix = requires(int (&a)[2], F f) { std::views::drop_while(a, f); };
static_assert(Prefix<bool(*)(int)> && Suffix<bool(*)(int)>);
static_assert(!Prefix<Mut> && !Suffix<Mut>);
static_assert(!Prefix<Wrong> && !Suffix<Wrong>);
static_assert(!Prefix<MoveOnly> && !Suffix<MoveOnly>);
