// One declaring class can occur at distinct offsets. The conversion to
// Both::* must survive both ordinary and deduced template arguments.
namespace adjusted {
struct Root {
  int value;
  int plus(int n) const { return value + n; }
  int scale(int n) const noexcept { return value * n; }
};
struct Left : Root { int l; };
struct Right : Root { int r; };
struct Both : Left, Right { int last; };
struct Leaf : Both { int more; };
using LP = int (Left::*)(int) const;
using RP = int (Right::*)(int) const;
using MP = int (Both::*)(int) const;
using FP = int (Leaf::*)(int) const;
#define LEFT static_cast<LP>(&Root::plus)
#define RIGHT static_cast<RP>(&Root::plus)
#define FIRST static_cast<MP>(LEFT)
#define SECOND static_cast<MP>(RIGHT)
#define DEEP static_cast<FP>(static_cast<RP>(&Root::scale))

template<MP P> int call(const Both &b) { return (b.*P)(2); }
template<auto P, class T> int read(const T &v, int n) { return (v.*P)(n); }
template<MP P, MP Q> int diff(const Both &b) {
  return (b.*P)(2) - (b.*Q)(1);
}
template<auto P> struct Key {};
int which(Key<FIRST>);
int which(Key<SECOND>);

#ifdef PROVIDER
int which(Key<FIRST>) { return 40; }
int which(Key<SECOND>) { return 2; }
#define INSTANCE template
#else
#define INSTANCE extern template
#endif
INSTANCE int call<FIRST>(const Both &);
INSTANCE int call<SECOND>(const Both &);
INSTANCE int read<LEFT, Left>(const Left &, int);
INSTANCE int read<RIGHT, Right>(const Right &, int);
INSTANCE int read<FIRST, Both>(const Both &, int);
INSTANCE int read<SECOND, Both>(const Both &, int);
INSTANCE int read<DEEP, Leaf>(const Leaf &, int);
INSTANCE int diff<FIRST, SECOND>(const Both &);
INSTANCE int diff<SECOND, FIRST>(const Both &);
} // namespace adjusted

#ifndef PROVIDER
int main() {
  using namespace adjusted;
  Leaf f{{{{20}, 1}, {{40}, 3}, 4}, 5};
  if (call<FIRST>(f) != 22 || call<SECOND>(f) != 42)
    return 1;
  if (read<LEFT, Left>(f, 3) != 23 || read<RIGHT, Right>(f, 3) != 43)
    return 2;
  if (read<FIRST, Both>(f, 4) != 24 || read<SECOND, Both>(f, 4) != 44 ||
      read<DEEP, Leaf>(f, 2) != 80)
    return 3;
  if (diff<FIRST, SECOND>(f) != -19 || diff<SECOND, FIRST>(f) != 21 ||
      &call<FIRST> == &call<SECOND>)
    return 4;
  return which(Key<FIRST>{}) + which(Key<SECOND>{});
}
#endif
