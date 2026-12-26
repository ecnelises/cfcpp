/* cf-test
purpose = "Keep a staged explicit specialization incomplete even through substitution, nested requirements, alignment and failed probes."
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate", "meta.reflection.substitute", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template <class T> struct Slot {
  using original = T;
  int n;
};
template <class T> using Original = typename T::original;
template <class T> using Pointer = T *;
template <class T> using Buffer = int[sizeof(T)];
template <class T>
  requires requires { sizeof(T); }
struct Complete {};
template <class T> auto read(T t) -> decltype(t.n);

constexpr auto staged = ^^Slot<int>;
consteval {
  define_aggregate(staged, {data_member_spec(^^int, {
                                                        .name = "value"})});
  if (can_substitute(^^Original,
                     {
                         staged}) ||
      can_substitute(^^Buffer,
                     {
                         staged}) ||
      can_substitute(^^Complete,
                     {
                         staged}) ||
      can_substitute(^^read, {
                                 staged}))
    throw 1;
  try {
    (void)substitute(^^Original, {
                                     staged});
    throw 2;
  } catch (const exception &) {
  }
  try {
    (void)data_member_spec(staged, {.name = "incomplete", .alignment = 16});
    throw 3;
  } catch (const exception &) {
  }
  if (!can_substitute(^^Pointer,
                      {
                          staged}) ||
      is_complete_type(staged))
    throw 4;
  auto other = ^^Slot<char>;
  if (!can_substitute(^^Original,
                      {
                          other}) ||
      !can_substitute(^^Buffer,
                      {
                          other}) ||
      !can_substitute(^^Complete,
                      {
                          other}) ||
      !can_substitute(^^read, {
                                  other}))
    throw 5;
}
static_assert(is_complete_type(staged));
static_assert(template_of(staged) == ^^Slot);
static_assert(!can_substitute(^^Original, {
                                              staged}));
int main() {
  Slot<int> a{40};
  Slot<char> b{2};
  return a.value + b.n;
}
