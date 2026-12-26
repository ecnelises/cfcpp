/* cf-test
purpose = "Semantic class templates support injected-class-name self-references and dependent template-id base constructor initializers."
clauses = ["module.interface", "temp.local", "class.base.init"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_self.cppm"]
*/
import semantic_template_self;

constexpr Vec2<int> a{2, 3};
constexpr Vec2<int> b{a, 4};
constexpr Vec2<int> c = a + b;
constexpr Vec2<int> d = c - a;
constexpr Vec2<int> e = a.scaled(2);

static_assert(b.x == 8 && b.y == 12);
static_assert(c.x == 10 && c.y == 15);
static_assert(d.x == 8 && d.y == 12);
static_assert(a.dot(e) == 26);
static_assert(e.from_ptr(&a) == 15);

constexpr DerivedPair<int> dp{10, 20, 12};
static_assert(dp.first == 10 && dp.second == 20 && dp.get_tag() == 12);
static_assert(dp.pair_sum() == 30);

int main() {
  Vec2<int> ra{2, 3};
  Vec2<int> rb{ra, 4};
  Vec2<int> rc = ra + rb;
  Vec2<int> rd = rc - ra;
  Vec2<int> re = ra.scaled(2);
  DerivedPair<int> rdp{10, 20, 12};
  bool ok = rb.x == 8 && rb.y == 12 && rd.x == 8 && rd.y == 12 &&
            ra.dot(re) == 26 && re.from_ptr(&ra) == 15 &&
            rdp.pair_sum() == 30;
  return ok ? rdp.first + rdp.second + rdp.get_tag() : 1;
}
