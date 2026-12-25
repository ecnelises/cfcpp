/* cf-test
purpose = "Reflect implicit and declared special member functions on aggregates, move-only types, const/reference members, user-provided destructors, and class template specializations."
clauses = ["meta.reflection.queries", "meta.reflection.member.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;

struct Agg {
  int x;
};
struct UserCtor {
  int x;
  constexpr UserCtor(int v) : x(v) {}
};
struct MoveOnly {
  int x;
  MoveOnly() = default;
  MoveOnly(const MoveOnly &) = delete;
  MoveOnly &operator=(const MoveOnly &) = delete;
  MoveOnly(MoveOnly &&) = default;
  MoveOnly &operator=(MoveOnly &&) = default;
  ~MoveOnly() = default;
};
struct UserDtor {
  int x;
  ~UserDtor() {}
};
struct ConstField {
  const int x;
};
struct RefField {
  int &r;
};
struct Defaulted {
  int x;
  Defaulted() = default;
};
template <class T> struct Box {
  T v;
};

consteval int count_if(info r, bool (*pred)(info)) {
  int n = 0;
  for (info m : members_of(r, access_context::unchecked()))
    if (pred(m))
      ++n;
  return n;
}
consteval bool is_impl_move_ctor(info m) {
  return is_move_constructor(m) && !is_user_declared(m);
}
consteval bool is_impl_move_assign(info m) {
  return is_move_assignment(m) && !is_user_declared(m);
}
consteval bool def_ctor_deleted(info r) {
  for (info m : members_of(r, access_context::unchecked()))
    if (is_default_constructor(m))
      return is_deleted(m);
  return false;
}
consteval bool copy_assign_deleted(info r) {
  for (info m : members_of(r, access_context::unchecked()))
    if (is_copy_assignment(m))
      return is_deleted(m);
  return false;
}

static_assert(count_if(^^Agg, is_special_member_function) == 6);
static_assert(count_if(^^Agg, is_user_declared) == 0);
static_assert(count_if(^^Agg, is_defaulted) == 6);
static_assert(count_if(^^UserCtor, is_special_member_function) == 5);
static_assert(count_if(^^UserCtor, is_user_declared) == 1);
static_assert(count_if(^^UserCtor, is_user_provided) == 1);
static_assert(count_if(^^MoveOnly, is_special_member_function) == 6);
static_assert(count_if(^^MoveOnly, is_deleted) == 2);
static_assert(count_if(^^MoveOnly, is_user_declared) == 6);
static_assert(count_if(^^MoveOnly, is_user_provided) == 0);
static_assert(count_if(^^UserDtor, is_special_member_function) == 4);
static_assert(count_if(^^UserDtor, is_impl_move_ctor) == 0);
static_assert(count_if(^^UserDtor, is_impl_move_assign) == 0);
static_assert(count_if(^^Defaulted, is_user_declared) == 1);
static_assert(count_if(^^Defaulted, is_user_provided) == 0);
static_assert(count_if(^^Defaulted, is_defaulted) == 6);
static_assert(def_ctor_deleted(^^ConstField));
static_assert(copy_assign_deleted(^^ConstField));
static_assert(def_ctor_deleted(^^RefField));
static_assert(copy_assign_deleted(^^RefField));
static_assert(count_if(^^Box<MoveOnly>, is_special_member_function) == 6);
static_assert(count_if(^^Box<MoveOnly>, is_deleted) == 2);
static_assert(def_ctor_deleted(^^Box<const int>));
static_assert(copy_assign_deleted(^^Box<int &>));

int main() {
  return count_if(^^Agg, is_special_member_function) * 7;
}
