/* cf-test
purpose = "Adding and removing top-level cv reaches array elements and stops at pointer and reference boundaries"
clauses = ["meta.trans.cv", "meta.unary.prop", "meta.trans.other"]
mode = "constexpr"
*/
#include <type_traits>
struct Incomplete;
using Matrix = const volatile int[][3];
static_assert(std::is_const_v<Matrix> && std::is_volatile_v<Matrix>);
static_assert(std::is_same_v<std::remove_const_t<Matrix>, volatile int[][3]>);
static_assert(std::is_same_v<std::remove_volatile_t<Matrix>, const int[][3]>);
static_assert(std::is_same_v<std::remove_cv_t<Matrix>, int[][3]>);
static_assert(std::is_same_v<std::add_cv_t<int[][3]>, Matrix>);
static_assert(std::is_same_v<std::remove_cvref_t<Matrix &>, int[][3]>);
static_assert(std::is_same_v<std::add_const_t<Incomplete>, const Incomplete>);
static_assert(std::is_same_v<std::add_volatile_t<const int *>, const int *volatile>);
static_assert(std::is_same_v<std::remove_cv_t<const int *volatile>, const int *>);
static_assert(std::is_same_v<std::add_cv_t<const int &>, const int &>);
static_assert(!std::is_const_v<const int &> && !std::is_volatile_v<Matrix &&>);
static_assert(std::is_void_v<const volatile void> && !std::is_object_v<const void>);
static_assert(std::is_object_v<Incomplete> && std::is_object_v<Matrix>);
