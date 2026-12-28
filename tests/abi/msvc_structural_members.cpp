// A member pointer used as a subobject has a different encoding from a
// standalone template argument. Exercise both owner and field identity.
namespace pointers {
struct Left {
  int x;
  int add(int n) const { return x + n; }
};
struct Right {
  int y;
  int mul(int n) const { return y * n; }
};
struct Pair : Left, Right {
  int z;
  int sub(int n) const { return z - n; }
};
using Fn = int (Pair::*)(int) const;
using Data = int Pair::*;
struct Slot {
  Fn fn;
  Data field;
  int bias;
};
struct One {
  int (Left::*f)(int) const;
  int Left::*p;
};
struct Table {
  Fn calls[2];
  Data fields[2];
};
struct Choice {
  union {
    int x;
    int y;
  };
  union {
    int a;
    int b;
  };
};

template<Slot S> int apply(const Pair &v) {
  return S.fn && S.field ? (v.*S.fn)(v.*S.field) + S.bias : S.bias;
}
template<One S> int single(const Left &v) {
  return S.f && S.p ? (v.*S.f)(v.*S.p) : -1;
}
template<Table S> int sum(const Pair &v) {
  return (v.*S.calls[0])(v.*S.fields[1]) + (v.*S.calls[1])(v.*S.fields[0]);
}
template<Choice C> int chosen() { return C.x + C.b; }
template<Choice C> struct Tag {};
int variant(Tag<Choice{{1}, {2}}>);
int variant(Tag<Choice{.y = 1, .b = 2}>);
const Slot *remote();
const Choice *choice();

#define ADD static_cast<Fn>(&Left::add)
#define X static_cast<Data>(&Left::x)
#define ROW Slot{ADD, X, 2}
#define TABLE                                                                  \
  Table {                                                                      \
    {ADD, &Pair::sub}, { X, &Pair::z }                                         \
  }
#ifdef PROVIDER
int variant(Tag<Choice{{1}, {2}}>) { return 4; }
int variant(Tag<Choice{.y = 1, .b = 2}>) { return 5; }
template<Slot S> const Slot *address() { return &S; }
template<Choice C> const Choice *branch() { return &C; }
const Slot *remote() { return address<ROW>(); }
const Choice *choice() { return branch<Choice{.x = 40, .b = 2}>(); }
#define INSTANCE template
#else
template<Slot S> const Slot *local() { return &S; }
template<Choice C> const Choice *selected() { return &C; }
#define INSTANCE extern template
#endif
INSTANCE int apply<ROW>(const Pair &);
INSTANCE int apply<Slot{&Pair::sub, X, 20}>(const Pair &);
INSTANCE int apply<Slot{&Pair::sub, &Pair::z, 17}>(const Pair &);
INSTANCE int apply<Slot{&Pair::sub, nullptr, 11}>(const Pair &);
INSTANCE int single<One{&Left::add, &Left::x}>(const Left &);
INSTANCE int single<One{nullptr, nullptr}>(const Left &);
INSTANCE int sum<TABLE>(const Pair &);
INSTANCE int chosen<Choice{.x = 40, .b = 2}>();
} // namespace pointers

#ifndef PROVIDER
int main() {
  using namespace pointers;
  Pair p{{20}, {2}, 42};
  if (apply<ROW>(p) != 42)
    return 10;
  if (apply<Slot{&Pair::sub, X, 20}>(p) != 42)
    return 11;
  if (apply<Slot{&Pair::sub, &Pair::z, 17}>(p) != 17)
    return 12;
  if (apply<Slot{&Pair::sub, nullptr, 11}>(p) != 11)
    return 13;
  if (single<One{&Left::add, &Left::x}>(p) != 40 ||
      single<One{nullptr, nullptr}>(p) != -1 || sum<TABLE>(p) != 84)
    return 2;
  if (chosen<Choice{.x = 40, .b = 2}>() != 42 ||
      variant(Tag<Choice{{1}, {2}}>{}) != 4 ||
      variant(Tag<Choice{.y = 1, .b = 2}>{}) != 5)
    return 3;
  if (remote() != local<ROW>() ||
      choice() != selected<Choice{.x = 40, .b = 2}>())
    return 4;
  return (p.*remote()->fn)(p.*remote()->field) + choice()->b;
}
#endif
