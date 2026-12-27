// Pass single and multiple inheritance member function pointers across
// the object boundary in each direction. None of the classes has a vptr.
namespace methods {
struct Left {
  int x;
  int add(int) const;
  int change(int) &;
};
struct Right {
  int y;
  int sum(int) const noexcept;
};
struct Child : Left {};
struct Both : Left, Right {
  int z;
  int total(int) const;
};
struct More : Both {};
using First = int (Left::*)(int) const;
using Second = int (Right::*)(int) const noexcept;
using Mutator = int (Left::*)(int) &;
using One = int (Child::*)(int) const;
using Two = int (Both::*)(int) const;
using Three = int (More::*)(int) const;
static_assert(sizeof(First) == 8 && sizeof(One) == 8);
static_assert(sizeof(Two) == 16 && sizeof(Three) == 16);
static_assert(alignof(First) == 8 && alignof(Two) == 8);

extern First global;
extern Two adjusted;
extern Second exact;
First choose(First, First);
Two extend(Second);
Two widen(First);
bool same(const Two &, const Two &);
int apply(Both &, First, Two, Second, int);
int edit(Left &, Mutator, int);
struct Picker {
  int right;
  First single(First) const;
  Two select(Two, Two) const;
};
template<class T> T echo(T f) { return f; }

#ifdef PROVIDER
template First echo<First>(First);
template Two echo<Two>(Two);
int Left::add(int n) const { return x + n; }
int Left::change(int n) & { return x += n; }
int Right::sum(int n) const noexcept { return y + n; }
int Both::total(int n) const { return x + y + z + n; }

First global = &Left::add;
Second exact = &Right::sum;
Two adjusted = &Right::sum;
First choose(First a, First b) { return a ? a : b; }
Two extend(Second p) { return p; }
Two widen(First p) { return p; }
bool same(const Two &a, const Two &b) { return a == b && !(a != b); }
int apply(Both &obj, First a, Two b, Second c, int n) {
  return (obj.*a)(1) + (obj.*b)(2) + (obj.*c)(n);
}
int edit(Left &obj, Mutator m, int n) { return (obj.*m)(n); }
First Picker::single(First p) const { return right ? p : nullptr; }
Two Picker::select(Two a, Two b) const { return right ? b : a; }
#else
extern template First echo<First>(First);
extern template Two echo<Two>(Two);
#endif
} // namespace methods

#ifndef PROVIDER
int main() {
  using namespace methods;
  Both obj{{10}, {12}, 18};
  Picker pick{1};
  First p = choose(nullptr, &Left::add);
  if (!p || p != global || (obj.*pick.single(p))(32) != 42)
    return 1;
  Two left = widen(p);
  Two right = extend(exact);
  if (left == right || right != adjusted || (obj.*right)(30) != 42)
    return 2;
  if ((obj.*pick.select(left, right))(4) != 16 ||
      (obj.*pick.select(right, &Both::total))(2) != 42)
    return 3;
  if (apply(obj, p, right, exact, 5) != 42)
    return 4;
  if (extend(nullptr) || widen(nullptr) || pick.select(left, nullptr))
    return 5;
  if ((obj.*echo(p))(32) != 42 || (obj.*echo(right))(30) != 42)
    return 6;
  // Changing padding bytes must not affect equality or dispatch.
  unsigned char *bytes = reinterpret_cast<unsigned char *>(&right);
  for (int i = 12; i < 16; ++i)
    bytes[i] = 0x55;
  if (!same(adjusted, right) || (obj.*right)(30) != 42)
    return 7;
  if (edit(obj, &Left::change, 32) != 42 || obj.x != 42)
    return 8;
  return 42;
}
#endif
