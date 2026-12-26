/* cf-test
purpose = "Support C++26 splice expressions as template-template arguments, including direct, template-prefixed, alias, namespace-qualified, and nested class templates."
clauses = ["temp.arg.template", "basic.splice"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

template <class T> struct Box {
  T x;
};

template <class T> using WrapAlias = Box<T>;

namespace NS {
template <class T> struct Inner {
  T x;
};
} // namespace NS

struct Owner {
  template <class T> struct Nested {
    T x;
  };
};

template <template <class> class C> constexpr int make(int v) {
  return C<int>{v}.x;
}

template <template <class> class C> struct Holder {
  C<int> inner;
};

constexpr int check_all() {
  int a = make<[:^^Box:]>(6);
  int b = make<template [:^^Box:]>(6);
  int c = Holder<[:^^Box:]>{{6}}.inner.x;
  int d = Holder<template [:^^Box:]>{{6}}.inner.x;
  int e = Holder<[:^^WrapAlias:]>{{6}}.inner.x;
  int f = Holder<[:^^NS:]::Inner>{{6}}.inner.x;
  int g = Holder<[:^^Owner::Nested:]>{{6}}.inner.x;
  return a + b + c + d + e + f + g;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
