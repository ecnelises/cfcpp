struct Forward;
struct A {
  int value;
};
struct B {
  int value;
};
union U {
  int v;
};
enum class E : unsigned short { V = 1 };
struct Base {
  virtual ~Base() = default;
  virtual int f() = 0;
};
struct Derived final : Base {
  int f() override { return 42; }
};
struct Empty {};
struct Explicit {
  explicit Explicit(int) noexcept {};
};
struct Removed {
  Removed() = delete;
};
class Secret {
  Secret() = default;
};
struct Gone {
  ~Gone() = delete;
};
static_assert(__is_class(Forward) && !__is_class(U) && __is_union(U));
static_assert(__is_standard_layout(A) && __is_trivial(A) &&
              __is_trivially_copyable(A) && __is_aggregate(A));
static_assert(__has_unique_object_representations(A) &&
              !__has_unique_object_representations(double));
static_assert(__is_base_of(Base, Derived) && __is_empty(Empty) &&
              !__is_base_of(U, U));
static_assert(__is_polymorphic(Base) && __has_virtual_destructor(Base) &&
              __is_final(Derived) && __is_abstract(Base));
static_assert(__is_constructible(A) && !__is_constructible(Removed) &&
              __is_constructible(Explicit, int) && !__is_constructible(Secret));
static_assert(__is_constructible(A, const A &) &&
              __is_trivially_constructible(A, A &&) &&
              __is_nothrow_constructible(A, A &&));
static_assert(__is_assignable(A &, const A &) && !__is_assignable(int, int) &&
              __is_trivially_assignable(int &, int) &&
              __is_nothrow_assignable(int &, long));
static_assert(__is_destructible(A) && __is_trivially_destructible(A) &&
              __is_nothrow_destructible(Explicit) && !__is_destructible(Gone));
static_assert(__is_convertible_to(Derived *, Base *) &&
              !__is_convertible_to(int, Explicit) &&
              __is_convertible_to(int, long));
static_assert(__is_layout_compatible(A, B) &&
              __is_pointer_interconvertible_base_of(Empty, Empty));
static_assert(__reference_constructs_from_temporary(const int &, double) &&
              !__reference_converts_from_temporary(const int &, int &));
static_assert(__is_enum(E) && __is_pod(A));
using Underlying = __underlying_type(E);
static_assert(sizeof(Underlying) == 2);
template <class T, class... Args>
constexpr bool constructible = __is_constructible(T, Args...);
static_assert(constructible<A> && constructible<Explicit, int> &&
              !constructible<Secret>);
template <class T>
  requires __is_constructible
(T, int) int select() {
  return 40;
}
int select(decltype(nullptr)) { return 2; }
int select(int *) { return 1; }
int main() { return select<Explicit>() + select(__nullptr); }
