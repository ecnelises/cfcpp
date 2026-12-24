/* cf-test
purpose = "Distinguish cv-qualified pointers, null pointer types and pointers to members of incomplete classes"
clauses = ["meta.trans.ptr", "meta.unary.cat", "meta.unary.comp", "meta.trans.other"]
mode = "constexpr"
*/
#include <type_traits>
struct Owner;
using P = const int *volatile *const;
using M = int *Owner::*const;
using F = void (Owner::*)(int) const & noexcept;
using Null = const volatile decltype(nullptr);
static_assert(std::is_pointer_v<P> && !std::is_pointer_v<P &>);
static_assert(std::is_same_v<std::remove_pointer_t<P>, const int *volatile>);
static_assert(std::is_same_v<std::remove_pointer_t<P &>, P &>);
static_assert(std::is_same_v<std::remove_pointer_t<volatile int>, volatile int>);
static_assert(std::is_same_v<std::remove_pointer_t<M>, M>);
static_assert(std::is_same_v<std::add_pointer_t<P &&>, P *>);
static_assert(std::is_same_v<std::decay_t<P &&>, const int *volatile *>);
static_assert(std::is_member_pointer_v<M> && !std::is_pointer_v<M>);
static_assert(std::is_member_object_pointer_v<M> && !std::is_member_function_pointer_v<M>);
static_assert(std::is_member_function_pointer_v<const volatile F>);
static_assert(!std::is_member_object_pointer_v<F> && !std::is_member_pointer_v<F &>);
static_assert(!std::is_member_pointer_v<F *> && std::is_pointer_v<F *>);
static_assert(std::is_null_pointer_v<Null> && !std::is_pointer_v<Null>);
static_assert(!std::is_null_pointer_v<void *>);
