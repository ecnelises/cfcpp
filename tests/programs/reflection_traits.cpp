#include <cstdio>
#include <meta>
#include <tuple>
#include <variant>

namespace m = std::meta;
struct Base {
  virtual ~Base() = default;
  virtual void f() = 0;
};
struct Derived final : virtual Base {
  void f() override {}
};
struct Aggregate {
  int x;
};
enum class Number : unsigned short { one };
union Storage {
  int n;
  char c;
};
using Function = long(short) noexcept;
using Product = std::tuple<int>;
using Choice = std::variant<int, bool>;
using Grid = int[2][3];
using Method = void (Base::*)();

#define UNARY(Name, T) static_assert(m::Name##_type(^^T) == std::Name##_v<T>)
#define BINARY(Name, A, B)                                                     \
  static_assert(m::Name##_type(^^A, ^^B) == std::Name##_v<A, B>)
#define TRANSFORM(Name, T)                                                     \
  static_assert(m::Name(^^T) == m::dealias(^^std::Name##_t<T>))
UNARY(is_void, void);
UNARY(is_null_pointer, decltype(nullptr));
UNARY(is_integral, char16_t);
UNARY(is_floating_point, double);
UNARY(is_array, Grid);
UNARY(is_pointer, const char *);
UNARY(is_lvalue_reference, int &);
UNARY(is_rvalue_reference, char &&);
UNARY(is_member_object_pointer, int Aggregate::*);
UNARY(is_member_function_pointer, Method);
UNARY(is_enum, Number);
UNARY(is_union, Storage);
UNARY(is_class, Derived);
UNARY(is_function, Function);
UNARY(is_reflection, m::info);
UNARY(is_reference, long &);
UNARY(is_arithmetic, int);
UNARY(is_fundamental, float);
UNARY(is_object, Number);
UNARY(is_scalar, int *);
UNARY(is_compound, Grid);
UNARY(is_member_pointer, Method);
UNARY(is_const, const int);
UNARY(is_volatile, volatile int);
UNARY(is_trivially_copyable, Aggregate);
UNARY(is_standard_layout, Grid);
UNARY(is_empty, Aggregate);
UNARY(is_polymorphic, Base);
UNARY(is_abstract, Base);
UNARY(is_final, Derived);
UNARY(is_aggregate, Aggregate);
UNARY(is_structural, Aggregate);
UNARY(is_signed, int);
UNARY(is_unsigned, unsigned);
UNARY(is_bounded_array, Grid);
UNARY(is_unbounded_array, long[]);
UNARY(is_scoped_enum, Number);
UNARY(is_default_constructible, Aggregate);
UNARY(is_copy_constructible, Aggregate);
UNARY(is_move_constructible, Aggregate);
BINARY(is_assignable, int &, short);
UNARY(is_copy_assignable, Aggregate);
UNARY(is_move_assignable, Aggregate);
BINARY(is_swappable_with, int &, int &);
UNARY(is_swappable, Aggregate);
UNARY(is_destructible, Aggregate);
UNARY(is_trivially_default_constructible, Aggregate);
UNARY(is_trivially_copy_constructible, Aggregate);
UNARY(is_trivially_move_constructible, Aggregate);
BINARY(is_trivially_assignable, int &, short);
UNARY(is_trivially_copy_assignable, Aggregate);
UNARY(is_trivially_move_assignable, Aggregate);
UNARY(is_trivially_destructible, Aggregate);
UNARY(is_nothrow_default_constructible, Aggregate);
UNARY(is_nothrow_copy_constructible, Aggregate);
UNARY(is_nothrow_move_constructible, Aggregate);
BINARY(is_nothrow_assignable, int &, short);
UNARY(is_nothrow_copy_assignable, Aggregate);
UNARY(is_nothrow_move_assignable, Aggregate);
BINARY(is_nothrow_swappable_with, int &, int &);
UNARY(is_nothrow_swappable, Aggregate);
UNARY(is_nothrow_destructible, Aggregate);
UNARY(is_implicit_lifetime, Aggregate);
BINARY(is_same, const int, int);
BINARY(is_base_of, Base, Derived);
BINARY(is_virtual_base_of, Base, Derived);
BINARY(is_convertible, int &, short);
BINARY(is_nothrow_convertible, int &, short);
BINARY(is_layout_compatible, Number, unsigned short);
BINARY(is_pointer_interconvertible_base_of, Base, Derived);
TRANSFORM(remove_const, const int);
TRANSFORM(remove_volatile, volatile int);
TRANSFORM(remove_cv, const volatile int);
TRANSFORM(add_const, int);
TRANSFORM(add_volatile, int);
TRANSFORM(add_cv, int);
TRANSFORM(remove_reference, const int &);
TRANSFORM(add_lvalue_reference, long &&);
TRANSFORM(add_rvalue_reference, double);
TRANSFORM(make_signed, Number);
TRANSFORM(make_unsigned, long);
TRANSFORM(remove_extent, Grid);
TRANSFORM(remove_all_extents, Grid);
TRANSFORM(remove_pointer, const long *);
TRANSFORM(add_pointer, Function);
TRANSFORM(remove_cvref, const bool &);
TRANSFORM(decay, Grid);
TRANSFORM(underlying_type, Number);
TRANSFORM(unwrap_reference, std::reference_wrapper<long>);
TRANSFORM(unwrap_ref_decay, const std::reference_wrapper<int> &);
BINARY(is_applicable, Function, Product);
BINARY(is_nothrow_applicable, Function, Product);

#undef UNARY
#undef BINARY
#undef TRANSFORM
static_assert(m::is_constructible_type(^^long, {^^unsigned}));
static_assert(m::is_trivially_constructible_type(^^int, {^^short}));
static_assert(m::is_nothrow_constructible_type(^^int, {}));
static_assert(m::has_virtual_destructor(^^Base));
static_assert(m::has_unique_object_representations(^^Aggregate));
static_assert(m::reference_constructs_from_temporary(^^const int &, ^^double));
static_assert(!m::reference_converts_from_temporary(^^const int &, ^^int &));
static_assert(m::rank(^^Grid) == 2);
static_assert(m::extent(^^Grid, 1) == 3);
static_assert(m::is_invocable_type(^^Function, {^^int}));
static_assert(m::is_invocable_r_type(^^long, ^^Function, {^^int}));
static_assert(m::is_nothrow_invocable_type(^^Function, {^^short}));
static_assert(m::is_nothrow_invocable_r_type(^^long, ^^Function, {^^short}));
static_assert(m::common_type({^^int, ^^long, ^^double}) == ^^double);
static_assert(m::common_reference({^^int &, ^^const int &}) == ^^const int &);
static_assert(m::invoke_result(^^Function, {^^short}) == ^^long);
static_assert(m::tuple_size(^^Product) == 1);
static_assert(m::tuple_element(0, ^^Product) == ^^int);
static_assert(m::apply_result(^^Function, ^^Product) == ^^long);
static_assert(m::variant_size(^^Choice) == 2);
static_assert(m::variant_alternative(1, ^^Choice) == ^^bool);
static_assert(m::type_order(^^Function, ^^Grid) ==
              std::type_order_v<Function, Grid>);

int main() { std::puts("114 reflection traits"); }
