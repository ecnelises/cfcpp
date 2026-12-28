// Keep construction and destruction in the same image. Exercise both
// compilers' virtual base adjustments on storage supplied by the other.
#ifdef DLL_TEST
#ifdef PROVIDER
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif
#else
#define API
#endif

#include <typeinfo>
namespace view {
struct Root {
  int n = 17;
  virtual int read() const { return n; }
};
struct Left : virtual Root {
  int l = 2;
};
struct Right : virtual Root {
  int r = 3;
};
struct Join : Left, Right {
  int j = 4;
};
struct Outer : virtual Left {
  int x = 9;
};
struct Tag {
  int t = 6;
};
struct Other {
  int b = 25;
  virtual int other() const { return b; }
};
struct Pair : Root, Other {
  int p = 8;
};
struct Arm : virtual Pair {
  int a = 5;
  Arm() {}
  int other() const override { return b + a; }
};
struct Hold : virtual Arm, Tag {
  int h = 7;
};
struct West : Root {};
struct East : Root {};
struct Repeat : virtual West, virtual East, Other {};
struct Private : private virtual Root {
  Root *expose() { return this; }
};
struct Visible : Private, Right {};
struct Missing : virtual Root {};
struct Objects {
  Join *both;
  Root *shared;
  Left *left;
  Right *right;
  Outer *outer;
  Left *later;
  Root *earlier;
  Hold *holder;
  Arm *arm;
  Root *first;
  Other *second;
  Pair *pair;
  Tag *tag;
  Repeat *repeat;
  Other *unrelated;
  Root *west;
  Root *east;
  Visible *visible;
  Root *through_private;
};
using Check = int (*)(Objects *);
} // namespace view
extern "C" API int inspect_virtual_rtti(view::Check);
#ifdef PROVIDER
extern "C" API int inspect_virtual_rtti(view::Check check) {
  using namespace view;
  Join j;
  Outer outer;
  Hold h;
  Repeat r;
  Visible v;
  Objects sample{&j,
                 &j,
                 &j,
                 &j,
                 &outer,
                 &outer,
                 &outer,
                 &h,
                 &h,
                 &h,
                 &h,
                 &h,
                 &h,
                 &r,
                 &r,
                 static_cast<West *>(&r),
                 static_cast<East *>(&r),
                 &v,
                 v.expose()};
  return check(&sample);
}
#else
namespace view {
int check(Objects *p) {
  auto &x = *p;
  if (typeid(*x.shared) != typeid(Join) || typeid(*x.right) != typeid(Join))
    return 1;
  if (dynamic_cast<Join *>(x.shared) != x.both ||
      dynamic_cast<Left *>(x.shared) != x.left ||
      dynamic_cast<Right *>(x.shared) != x.right)
    return 2;
  if (dynamic_cast<Right *>(x.left) != x.right ||
      dynamic_cast<Left *>(x.right) != x.left)
    return 3;
  if (dynamic_cast<void *>(x.right) != x.both ||
      dynamic_cast<void *>(x.shared) != x.both ||
      dynamic_cast<Missing *>(x.shared))
    return 4;
  if (typeid(*x.later) != typeid(Outer) ||
      dynamic_cast<Outer *>(x.later) != x.outer ||
      dynamic_cast<Outer *>(x.earlier) != x.outer ||
      dynamic_cast<void *>(x.later) != x.outer)
    return 5;
  if (dynamic_cast<Left *>(x.earlier) != x.later ||
      &dynamic_cast<Left &>(*x.earlier) != x.later)
    return 6;
  if (typeid(*x.second) != typeid(Hold) || typeid(*x.first) != typeid(*x.arm))
    return 7;
  if (dynamic_cast<void *>(x.second) != x.holder ||
      dynamic_cast<void *>(x.arm) != x.holder)
    return 8;
  if (dynamic_cast<Tag *>(x.second) != x.tag ||
      dynamic_cast<Arm *>(x.second) != x.arm ||
      dynamic_cast<Hold *>(x.second) != x.holder)
    return 9;
  if (dynamic_cast<Pair *>(x.first) != x.pair ||
      dynamic_cast<Other *>(x.first) != x.second ||
      dynamic_cast<Root *>(x.second) != x.first)
    return 10;
  if (dynamic_cast<Root *>(x.unrelated) ||
      dynamic_cast<Repeat *>(x.west) != x.repeat ||
      dynamic_cast<Repeat *>(x.east) != x.repeat)
    return 11;
  if (dynamic_cast<West *>(x.east) != static_cast<West *>(x.repeat) ||
      dynamic_cast<East *>(x.west) != static_cast<East *>(x.repeat))
    return 12;
  if (dynamic_cast<Visible *>(x.through_private) != x.visible ||
      dynamic_cast<Right *>(x.through_private) !=
          static_cast<Right *>(x.visible))
    return 13;
  if (dynamic_cast<Private *>(x.through_private) !=
      static_cast<Private *>(x.visible))
    return 14;
  if (typeid(*x.second).hash_code() != typeid(Hold).hash_code())
    return 15;
  return x.shared->read() + x.second->other() - x.arm->a;
}
} // namespace view
int main() { return inspect_virtual_rtti(view::check); }
#endif
