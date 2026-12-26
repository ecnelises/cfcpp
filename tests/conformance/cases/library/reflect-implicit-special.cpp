/* cf-test
purpose = "Reflected implicit copy and move assignment operators are materialized on splice, address-of, and std::meta::extract, while deleted or ctor/dtor extractions throw std::meta::exception."
clauses = ["meta.reflection.member.queries", "meta.reflection.extract", "basic.splice"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

struct S {
  int x = 0;
};

struct Base {
  int a = 0;
};

struct Derived : Base {
  int b = 0;
};

struct Tracked {
  int v = 0;
  constexpr Tracked() = default;
  constexpr explicit Tracked(int n) : v(n) {}
  constexpr Tracked &operator=(const Tracked &o) {
    v = o.v + 1;
    return *this;
  }
};

struct Outer {
  Tracked t;
};

struct NonCopy {
  const int x = 1;
};

consteval std::meta::info find_copy_assign(std::meta::info type) {
  for (auto m :
       std::meta::members_of(type, std::meta::access_context::current()))
    if (std::meta::is_copy_assignment(m))
      return m;
  return {};
}

consteval std::meta::info find_move_assign(std::meta::info type) {
  for (auto m :
       std::meta::members_of(type, std::meta::access_context::current()))
    if (std::meta::is_move_assignment(m))
      return m;
  return {};
}

consteval std::meta::info find_default_ctor(std::meta::info type) {
  for (auto m :
       std::meta::members_of(type, std::meta::access_context::current()))
    if (std::meta::is_default_constructor(m))
      return m;
  return {};
}

consteval std::meta::info find_dtor(std::meta::info type) {
  for (auto m :
       std::meta::members_of(type, std::meta::access_context::current()))
    if (std::meta::is_destructor(m))
      return m;
  return {};
}

consteval bool reject_deleted_assign() {
  try {
    (void)std::meta::extract<NonCopy &(NonCopy::*)(const NonCopy &)>(
        find_copy_assign(^^NonCopy));
    return false;
  } catch (const std::meta::exception &) {
    return true;
  }
}

consteval bool reject_ctor_extract() {
  try {
    (void)std::meta::extract<void (S::*)()>(find_default_ctor(^^S));
    return false;
  } catch (const std::meta::exception &) {
    return true;
  }
}

consteval bool reject_dtor_extract() {
  try {
    (void)std::meta::extract<void (S::*)()>(find_dtor(^^S));
    return false;
  } catch (const std::meta::exception &) {
    return true;
  }
}

constexpr int run_all() {
  S a{1}, b{10};
  a.[:find_copy_assign(^^S):](b);

  S c{2}, d{5};
  c.[:find_move_assign(^^S):](static_cast<S &&>(d));

  auto pmf = &[:find_move_assign(^^S):];
  S e{0}, f{7};
  (e.*pmf)(static_cast<S &&>(f));

  auto ext =
      std::meta::extract<S &(S::*)(const S &)>(find_copy_assign(^^S));
  S g{0}, h{4};
  (g.*ext)(h);

  Derived d1{{1}, 2}, d2{{3}, 4};
  d1.[:find_copy_assign(^^Derived):](d2);

  Outer o1{Tracked{0}}, o2{Tracked{8}};
  o1.[:find_copy_assign(^^Outer):](o2); // o1.t.v == 9

  return a.x + c.x + e.x + g.x + d1.a + d1.b + o1.t.v;
}

static_assert(reject_deleted_assign());
static_assert(reject_ctor_extract());
static_assert(reject_dtor_extract());
static_assert(run_all() == 42);

int main() { return run_all(); }
