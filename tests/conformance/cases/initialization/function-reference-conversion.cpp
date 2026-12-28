/* cf-test
purpose = "A conversion function returning a non-throwing function lvalue can bind a reference to the same signature without noexcept."
clauses = ["dcl.init.ref", "conv.fctptr", "except.spec", "over.match.ref", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
using Plain = int(int);
using Safe = int(int) noexcept;
int add(int n) noexcept { return n + 12; }
struct Lookup {
  operator Safe &() const noexcept { return add; }
};
struct Deleted {
  operator Safe &() const = delete;
};
static_assert(std::is_nothrow_convertible_v<Safe &, Plain &>);
static_assert(std::is_constructible_v<Plain &&, Safe &>);
static_assert(!std::is_convertible_v<Plain &, Safe &>);
static_assert(std::is_nothrow_convertible_v<Lookup, Plain &>);
static_assert(!std::is_convertible_v<Deleted, Plain &>);
static_assert(!std::is_convertible_v<Lookup, long (&)(int)>);
int main() {
  Plain &fn = Lookup{};
  return &fn == &add ? fn(30) : 1;
}
