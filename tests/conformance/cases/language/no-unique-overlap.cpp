/* cf-test
purpose = "Overlap empty [[no_unique_address]] data members with non-empty members while keeping distinct addresses for same-type subobjects."
clauses = ["dcl.attr.nouniqueaddr", "intro.object"]
mode = "run"
result = 42
*/
#include <cstddef>
struct Empty {};
struct Empty2 {};
struct Pair {
  [[no_unique_address]] Empty e;
  int x;
};
struct After {
  int x;
  [[no_unique_address]] Empty e;
};
struct TwoEmpty {
  [[no_unique_address]] Empty a;
  [[no_unique_address]] Empty b;
};
struct DiffEmpty {
  [[no_unique_address]] Empty a;
  [[no_unique_address]] Empty2 b;
};
struct NonEmptyAfter {
  [[no_unique_address]] Empty a;
  Empty b;
};
struct Tail {
  int x;
  [[no_unique_address]] Empty a;
  [[no_unique_address]] Empty b;
};
struct EmptyBase : Empty {};
struct Nested {
  [[no_unique_address]] EmptyBase eb;
  Empty e;
};
static_assert(sizeof(Pair) == sizeof(int));
static_assert(offsetof(Pair, e) == 0 && offsetof(Pair, x) == 0);
static_assert(sizeof(After) == sizeof(int));
static_assert(offsetof(After, x) == 0 && offsetof(After, e) == 0);
static_assert(sizeof(TwoEmpty) == 2);
static_assert(offsetof(TwoEmpty, a) == 0 && offsetof(TwoEmpty, b) == 1);
static_assert(sizeof(DiffEmpty) == 1);
static_assert(offsetof(DiffEmpty, a) == 0 && offsetof(DiffEmpty, b) == 0);
static_assert(sizeof(NonEmptyAfter) == 2);
static_assert(offsetof(NonEmptyAfter, a) == 0 && offsetof(NonEmptyAfter, b) == 1);
static_assert(sizeof(Tail) == 8);
static_assert(offsetof(Tail, x) == 0 && offsetof(Tail, a) == 0 && offsetof(Tail, b) == 4);
static_assert(sizeof(Nested) == 2);
int main() {
  Pair p{{}, 42};
  p.e = Empty{};
  After a{42, {}};
  a.e = Empty{};
  TwoEmpty te{};
  Nested n{};
  if (static_cast<const void *>(&p.e) != static_cast<const void *>(&p.x))
    return 1;
  if (&te.a == &te.b)
    return 2;
  if (static_cast<const void *>(static_cast<const Empty *>(&n.eb)) ==
      static_cast<const void *>(&n.e))
    return 3;
  return p.x == 42 && a.x == 42 ? 42 : 4;
}
