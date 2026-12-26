/* cf-test
purpose = "Use the same list-initialization rules for template members, variables, parameters and return values across a module boundary."
clauses = ["module.interface", "dcl.init.aggr", "dcl.init.list", "temp.inst"]
mode = "run"
result = 42
units = ["units/semantic_template_lists.cppm"]
*/
import semantic_template_lists;

static_assert(sizeof(line<40>) == 2 * sizeof(Point));
static_assert(sizeof(Grouped<int, 40>::stops) == 2 * sizeof(Point));
static_assert(Grouped<int, 40>::low + Grouped<int, 40>::right == 42);
static_assert(Grouped<int, 40>::middle + Grouped<int, 40>::left == 42);
static_assert(Grouped<int, 40>::high == 42);
static_assert(line<40>[1].x == 41 && line<40>[1].y == 3);
static_assert(Batch<40>::origin.x == 40 && direct<2>.x == 2);
static_assert(Batch<40>::table[0].y == 40 && Batch<40>::table[1].y == 2);
static_assert(Batch<40>::count == 2);
static_assert(shifted<39>().y == 40);
static_assert(total<Point>(40) == 42);
static_assert(folded(10, 30).x == 40);

int main() {
  Batch<40> b{};
  Extended<Number> ext{2};
  if (b.first.n != 40 || b.named.number.n != 41 || b.at().y != 40 ||
      ext.make(40).n + ext.n != 42)
    return 7;
  if (b.point.x != 2 || b.point.y != 40 || b.rows[1].x != 40 ||
      b.rows[1].y != 2 || b.rows[0].y != 40)
    return 1;
  if (b.path.ends[0].x != 40 || b.path.ends[1].x != 2 ||
      b.path.ends[1].y != 41 || b.path.length != 2)
    return 2;
  Selected<7> s{};
  if (s.get() != 7 || s.as<Point>().y != 7 || b.active.point.y != 40)
    return 3;
  Tagged<40> a{};
  Tagged<40> n{2};
  if (a.point.x + a.point.y != 42 || n.number != 2)
    return 6;
  Segment<39> seg{};
  if (seg.start.x != 2 || seg.start.y != 40 || seg.stops[0] != 40 ||
      seg.stops[1] != 39)
    return 4;
  Grouped<int, 40> g{};
  if (g.ptr || g.last || g.pair[0] != 40 || g.pair[1] != 41 ||
      g.to.x + g.to.y != 42 || g.x != 1 || g.y != 2 ||
      g.start.x + g.stops[1].y != 42 || g.stops[0].y != 40)
    return 8;
  auto p = b.shifted(2);
  auto q = b.copied<Point>();
  if (p.x != 40 || p.y != 2 || q.x != 40 || q.y != 2)
    return 5;
  return q.x + folded(12, 30).y;
}
