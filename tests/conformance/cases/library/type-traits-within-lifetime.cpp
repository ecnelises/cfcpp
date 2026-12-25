/* cf-test
purpose = "Support C++26 std::is_within_lifetime for active and inactive union members, nested unions, live and destroyed objects, null pointers, past-the-end pointers, and immediate escalation."
clauses = ["meta.const.eval"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_within_lifetime = 202306}
*/
#include <memory>
#include <type_traits>
#include <version>

static_assert(__cpp_lib_within_lifetime >= 202306L);

union Basic {
  int a;
  double b;
};

struct NonTrivial {
  int v;
  constexpr NonTrivial(int x) : v(x) {}
  constexpr ~NonTrivial() {}
};

union WithNonTrivial {
  int i;
  NonTrivial nt;
  constexpr WithNonTrivial() : i(0) {}
  constexpr ~WithNonTrivial() {}
};

union Nested {
  struct {
    int x;
    int y;
  } pair;
  long long raw;
};

consteval bool check_basic_union() {
  Basic u{10};
  if (!std::is_within_lifetime(&u.a) || std::is_within_lifetime(&u.b))
    return false;
  u.b = 3.5;
  return !std::is_within_lifetime(&u.a) && std::is_within_lifetime(&u.b);
}

consteval bool check_uninit_union() {
  Basic u;
  return !std::is_within_lifetime(&u.a) && !std::is_within_lifetime(&u.b);
}

consteval bool check_nested_union() {
  Nested n{.pair = {1, 2}};
  if (!std::is_within_lifetime(&n.pair) ||
      !std::is_within_lifetime(&n.pair.x) || std::is_within_lifetime(&n.raw))
    return false;
  n.raw = 7;
  return std::is_within_lifetime(&n.raw) &&
         !std::is_within_lifetime(&n.pair.x);
}

consteval bool check_lifetime_cycle() {
  WithNonTrivial u;
  if (!std::is_within_lifetime(&u.i) || std::is_within_lifetime(&u.nt))
    return false;
  std::construct_at(&u.nt, 42);
  if (std::is_within_lifetime(&u.i) || !std::is_within_lifetime(&u.nt))
    return false;
  std::destroy_at(&u.nt);
  if (std::is_within_lifetime(&u.nt))
    return false;
  std::construct_at(&u.i, 7);
  return std::is_within_lifetime(&u.i) && !std::is_within_lifetime(&u.nt);
}

consteval bool check_pointers() {
  const int val = 42;
  int arr[2]{10, 20};
  const int *p = nullptr;
  return !std::is_within_lifetime(p) && std::is_within_lifetime(&val) &&
         std::is_within_lifetime(&arr[0]) && std::is_within_lifetime(&arr[1]) &&
         !std::is_within_lifetime(arr + 2);
}

template <class T = int> constexpr bool check_escalated() {
  Basic u{10};
  return std::is_within_lifetime(&u.a) && !std::is_within_lifetime(&u.b);
}

constexpr bool check_if_consteval() {
  Basic u{10};
  if consteval {
    return std::is_within_lifetime(&u.a) && !std::is_within_lifetime(&u.b);
  }
  return false;
}

static_assert(check_basic_union());
static_assert(check_uninit_union());
static_assert(check_nested_union());
static_assert(check_lifetime_cycle());
static_assert(check_pointers());
static_assert(check_escalated());
static_assert(check_if_consteval());

int main() {
  constexpr bool ok = check_basic_union() && check_uninit_union() &&
                      check_nested_union() && check_lifetime_cycle() &&
                      check_pointers() && check_escalated() &&
                      check_if_consteval();
  return ok ? 42 : 1;
}
