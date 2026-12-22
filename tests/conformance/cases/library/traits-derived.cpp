/* cf-test
purpose = "Type traits expose the inheritance relation, abstractness and virtual destructor."
clauses = ["meta.rel","meta.unary.prop"]
mode = "constexpr"
*/
#include <type_traits>
struct A { virtual int f() = 0; virtual ~A() = default; };
struct D final : A { int f() override { return 42; } };
static_assert(std::is_base_of_v<A, D> && !std::is_base_of_v<D, A>);
static_assert(std::is_polymorphic_v<A> && std::is_abstract_v<A>);
static_assert(!std::is_abstract_v<D> && std::is_final_v<D>);
static_assert(std::has_virtual_destructor_v<D> && !std::is_aggregate_v<D>);
