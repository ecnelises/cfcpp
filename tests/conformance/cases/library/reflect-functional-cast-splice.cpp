/* cf-test
purpose = "Support functional casts, direct-list init, and CTAD with C++26 type splices"
clauses = ["basic.splice", "expr.type.conv"]
mode = "run"
result = 0
years = [26]
*/
#include <meta>

struct Pair {
  int a;
  int b;
};

struct CtorType {
  int sum;
  constexpr CtorType(int x, int y) : sum(x + y) {}
};

template <class T> struct Box {
  T value;
  constexpr Box(T v) : value(v) {}
};

template <class T> using AliasBox = Box<T>;

template <std::meta::info R> constexpr auto make_val(int v) {
  return [:R:](v);
}

static_assert([:^^int:](3.5) == 3);
static_assert([:^^int:]() == 0);
static_assert([:^^int:]{7} == 7);
static_assert(([:^^int:](3.5)) == 3);
static_assert(typename [:^^int:](3.5) == 3);

static_assert([:^^Pair:]{1, 2}.a == 1);
static_assert([:^^Pair:]{1, 2}.b == 2);
static_assert(typename [:^^Pair:]{3, 4}.a == 3);
static_assert([:^^CtorType:](10, 20).sum == 30);

static_assert([:^^Box<int>:]{42}.value == 42);
static_assert(template [:^^Box:]<int>{42}.value == 42);
static_assert(template [:^^Box:]<int>(42).value == 42);
static_assert(template [:^^AliasBox:]<int>{9}.value == 9);
static_assert([:^^Box:]{42}.value == 42);
static_assert(template [:^^Box:]{13}.value == 13);

static_assert(make_val<^^int>(11) == 11);
static_assert(make_val<^^Box<int>>(12).value == 12);

int main() {
  int a = [:^^int:](3.5);
  int b = [:^^int:]();
  int c = [:^^int:]{7};
  Pair p = [:^^Pair:]{1, 2};
  CtorType ct = [:^^CtorType:](10, 20);
  Box<int> b1 = template [:^^Box:]<int>{42};
  Box<int> b2 = template [:^^Box:]<int>(43);
  Box<int> b3 = [:^^Box:]{44};
  Box<int> b4 = template [:^^AliasBox:]<int>{9};
  int m1 = make_val<^^int>(11);
  Box<int> m2 = make_val<^^Box<int>>(12);
  bool ok = a == 3 && b == 0 && c == 7 && p.a == 1 && p.b == 2 &&
            ct.sum == 30 && b1.value == 42 && b2.value == 43 &&
            b3.value == 44 && b4.value == 9 && m1 == 11 && m2.value == 12;
  return ok ? 0 : 1;
}
