/* cf-test
purpose = "Probe a constructor's implicit argument conversion in an unrelated context without evaluating the constructor body."
clauses = ["meta.unary.prop", "class.conv.fct", "class.access", "temp.inst"]
mode = "constexpr"
*/
#include <type_traits>
struct Number { Number(int) noexcept; };
struct Good { operator int() noexcept; };
struct Risk { operator int(); };
struct Deleted { operator int() = delete; };
struct Explicit { explicit operator int() noexcept; };
class Private {
  operator int() const noexcept;
public:
  static bool test();
};
bool Private::test() {
  static_assert(!std::is_constructible_v<Number, Private>);
  return true;
}
template<class T> struct Lazy {
  Lazy(T) noexcept { static_assert(sizeof(T) == 0); }
};
static_assert(std::is_nothrow_constructible_v<Number, Good>);
static_assert(std::is_constructible_v<Number, Risk &>);
static_assert(!std::is_nothrow_constructible_v<Number, Risk &>);
static_assert(!std::is_constructible_v<Number, Deleted>);
static_assert(!std::is_constructible_v<Number, Explicit>);
static_assert(!std::is_constructible_v<Number, const Private &>);
static_assert(std::is_nothrow_constructible_v<Lazy<int>, int>);
