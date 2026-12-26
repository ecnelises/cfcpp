/* cf-test
purpose = "Resolve lifetime queries for containing objects, base subobjects, active union alternatives and erased array types."
clauses = ["meta.const.eval", "basic.life", "expr.static.cast", "conv.qual"]
mode = "run"
years = [26]
result = 42
reference_requires = {__cpp_lib_is_within_lifetime = 202603}
*/
#include <type_traits>
struct Base {
  int i;
};
struct Left {
  int n;
};
struct Pair : Left, Base {};
struct Prefix {
  int first;
};
struct Nested : Prefix, Pair {};
struct Holder {
  int pad;
  Nested data[2];
  Base other;
};
constexpr Holder h{};
constexpr const Base *base = &h.data[1];
static_assert(std::is_within_lifetime<Pair>(base));
static_assert(std::is_within_lifetime<Nested>(base));
static_assert(!std::is_within_lifetime<Nested>(&h.other));
static_assert(static_cast<const Nested *>(base) == &h.data[1]);

consteval bool check() {
  Holder local{};
  Base *p = &local.data[1];
  if (!std::is_within_lifetime<Pair>(p) || !std::is_within_lifetime<Nested>(p))
    return false;
  union U {
    Pair pair;
    int value;
  };
  U u{.pair = {}};
  Base *q = &u.pair;
  if (!std::is_within_lifetime<Pair>(q))
    return false;
  u.value = 42;
  if (std::is_within_lifetime<Pair>(q))
    return false;
  local.other.~Base();
  if (std::is_within_lifetime(&local.other) || !std::is_within_lifetime(&local))
    return false;
  int rows[3][2]{};
  int (*row)[] = &rows[1];
  const void *v = row;
  return std::is_within_lifetime<int[2]>(v) &&
         !std::is_within_lifetime<int[4]>(v) &&
         static_cast<const int (*)[2]>(v) == &rows[1] &&
         static_cast<const void *>(static_cast<const int (*)[]>(v)) == v;
}
static_assert(check());
int main() { return check() ? 42 : 1; }
