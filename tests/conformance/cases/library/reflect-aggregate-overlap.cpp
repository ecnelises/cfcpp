/* cf-test
purpose = "Apply over-alignment and [[no_unique_address]] same-type separation during std::meta::define_aggregate."
clauses = ["meta.reflection.define.aggregate", "dcl.attr.nouniqueaddr", "dcl.align"]
mode = "run"
result = 42
years = [26]
*/
#include <cstdint>
#include <meta>
using namespace std::meta;
struct Empty {};
struct TwoEmpty;
struct OverlapInt;
struct OverAligned;
consteval {
  define_aggregate(^^TwoEmpty,
                   {data_member_spec(^^Empty, {.name = "a", .no_unique_address = true}),
                    data_member_spec(^^Empty, {.name = "b", .no_unique_address = true})});
  define_aggregate(^^OverlapInt,
                   {data_member_spec(^^Empty, {.name = "e", .no_unique_address = true}),
                    data_member_spec(^^int, {.name = "x"})});
  define_aggregate(^^OverAligned,
                   {data_member_spec(^^int, {.name = "v", .alignment = 64})});
}
static_assert(sizeof(TwoEmpty) == 2);
static_assert(sizeof(OverlapInt) == sizeof(int));
static_assert(alignof(OverAligned) == 64);
static_assert(sizeof(OverAligned) == 64);
int main() {
  TwoEmpty te{};
  OverlapInt oi{{}, 42};
  OverAligned oa{42};
  bool ok = (&te.a != &te.b) &&
            (static_cast<const void *>(&oi.e) ==
             static_cast<const void *>(&oi.x)) &&
            ((reinterpret_cast<std::uintptr_t>(&oa) % 64) == 0);
  return ok && oi.x == 42 && oa.v == 42 ? 42 : 1;
}
