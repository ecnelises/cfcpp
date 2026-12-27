namespace grid {
union Coordinate { unsigned x; int y; };
struct Origin { long id; };
struct Spot : Origin {
  int point[2];
  Coordinate axis;
  unsigned flags : 3;
  int offset : 5;
};
struct Label { char text[4]; };
template<Spot S> const Spot *local() { return &S; }
template<Label L> const Label *word() { return &L; }
const Spot *peer();
const Label *other();
}
namespace grid {
template<Spot S> const Spot *remote() { return &S; }
template<Label L> const Label *text() { return &L; }
const Spot *peer() {
  return remote<Spot{{2 + 2}, {10, 32}, {.x = 2}, 7, -3}>();
}
const Label *other() { return text<Label{"a"}>(); }
}
