/* cf-test
purpose = "Semantic class templates support defaulted operator<=> (auto and explicit ordering categories, member, hidden friend by ref and value, and derived classes) with synthesized operator== and ordering operators."
clauses = ["module.interface", "class.spaceship", "class.compare.default"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_spaceship.cppm"]
*/
#include <compare>
import semantic_spaceship;

constexpr int check_all() {
  Key<int> a{1, 2}, b{1, 3}, c{1, 2};
  int score = 0;
  if (a == c)
    score += 4;
  if (a != b)
    score += 4;
  if (a < b)
    score += 4;
  if (b > a)
    score += 4;
  if (a <= c && b >= a)
    score += 4;

  FriendRef<int> r1{10}, r2{20};
  if (r1 < r2 && r1 != r2 && r2 > r1)
    score += 4;

  FriendVal<int> v1{3}, v2{3}, v3{4};
  if (v1 == v2 && v1 < v3 && (v1 <=> v2) == std::strong_ordering::equal)
    score += 5;

  DerivedKey<int> d1{{1}, 2}, d2{{1}, 5}, d3{{2}, 0};
  if (d1 < d2 && d2 < d3 && d1 != d3 && d1 == d1)
    score += 5;

  ExplicitStrong<int> s1{1}, s2{2};
  if (s1 < s2 && s1 == s1 && (s1 <=> s2) == std::strong_ordering::less)
    score += 4;

  ExplicitPartial<double> p1{1.0}, p2{2.0};
  if (p1 < p2 && (p1 <=> p1) == std::partial_ordering::equivalent)
    score += 4;

  return score;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
