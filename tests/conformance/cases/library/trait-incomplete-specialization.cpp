/* cf-test
purpose = "Type transformations need no definition of a pending class specialization"
clauses = ["temp.inst", "meta.trans.ptr", "meta.trans.cv", "meta.trans.ref", "meta.trans.other"]
mode = "constexpr"
*/
#include <type_traits>
template <class T> struct Lazy {
  static_assert(sizeof(T) == 0);
};
using T = Lazy<int>;
static_assert(std::is_object_v<T>);
static_assert(std::is_same_v<std::remove_cv_t<const T>, T>);
static_assert(std::is_same_v<std::add_pointer_t<T>, T *>);
static_assert(std::is_same_v<std::decay_t<const T &>, T>);
static_assert(std::is_same_v<std::add_lvalue_reference_t<T>, T &>);
