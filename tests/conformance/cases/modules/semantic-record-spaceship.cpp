/* cf-test
purpose = "Support defaulted operator<=> on ordinary exported classes in semantic modules"
clauses = ["module.interface", "class.spaceship"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_record_spaceship.cppm"]
*/
#include <compare>
import semantic_record_spaceship;

static_assert(Point{1, 2} < Point{1, 3});
static_assert(Point{1, 2} == Point{1, 2});
static_assert(Point{2, 0} > Point{1, 9});
static_assert(WeakVal{3} <= WeakVal{3});
static_assert(WeakVal{2} != WeakVal{5});
static_assert((PartialVal{1.0} <=> PartialVal{2.0}) < 0);
static_assert(FriendPoint{1, 2} < FriendPoint{2, 0});
static_assert(FriendPoint{1, 2} == FriendPoint{1, 2});

int main() {
  Point a{1, 2}, b{1, 3};
  WeakVal w1{4}, w2{5};
  PartialVal p1{1.5}, p2{1.5};
  FriendPoint f1{3, 4}, f2{3, 5};
  bool ok = a < b && a == a && w1 < w2 && p1 == p2 && f1 < f2 && f1 != f2;
  return ok ? 0 : 1;
}
