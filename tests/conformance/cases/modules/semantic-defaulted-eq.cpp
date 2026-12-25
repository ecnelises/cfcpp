/* cf-test
purpose = "Round-trip defaulted operator== (and synthesized operator!=) on semantic module classes with bases, nested records, and arrays."
clauses = ["module.interface", "class.eq"]
mode = "run"
result = 42
units = ["units/semantic_defaulted_eq.cppm"]
*/
import semantic_defaulted_eq;

static_assert(Record{{1}, {2, 3}, {4, 5}} == Record{{1}, {2, 3}, {4, 5}});
static_assert(Record{{1}, {2, 3}, {4, 5}} != Record{{1}, {2, 3}, {4, 6}});
static_assert(Record{{1}, {2, 3}, {4, 5}} != Record{{2}, {2, 3}, {4, 5}});
static_assert(Record{{1}, {2, 3}, {4, 5}} != Record{{1}, {9, 3}, {4, 5}});

int main() {
  Record a{{1}, {2, 3}, {4, 5}};
  Record b{{1}, {2, 3}, {4, 5}};
  Record c{{1}, {2, 3}, {4, 9}};
  if (!(a == b) || (a != b))
    return 1;
  if ((a == c) || !(a != c))
    return 2;
  return 42;
}
