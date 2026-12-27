/* cf-test
purpose = "Share structural parameter objects across independently named specializations and distinguish union variants and bit-field values."
clauses = ["temp.type", "temp.param", "basic.def.odr"]
mode = "run"
result = 42
units = ["units/identity-parameter-subobjects.cc"]
*/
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
int main() {
  using namespace grid;
  auto p = local<Spot{{4}, {10, 32}, {.x = 2}, 7, -3}>();
  if (peer() != p || p->id != 4 || p->flags != 7 || p->offset != -3)
    return 1;
  if (p == local<Spot{{4}, {10, 32}, {.y = 2}, 7, -3}>() ||
      p == local<Spot{{4}, {10, 32}, {.x = 2}, 7, -2}>())
    return 2;
  if (word<Label{{'a', 0, 0, 0}}>() != other())
    return 3;
  return p->point[0] + p->point[1];
}
