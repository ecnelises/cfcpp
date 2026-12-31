/* cf-test
purpose = "Retain an empty list, nested braces and a designator in dependent call arguments."
clauses = ["module.import", "dcl.init.list", "expr.call", "dcl.init.aggr"]
units = ["units/semantic_argument_clauses.cppm"]
mode = "run"
result = 42
*/
import semantic_argument_clauses;
struct Item { int pad, n; };
struct Row { int data[1]; };
struct ReadItem {
  constexpr int operator()(Item a) const { return a.n - a.pad; }
};
struct ReadRow {
  constexpr int operator()(Row a) const { return a.data[0]; }
};
static_assert(empty(ReadItem{}) == 0);
static_assert(nested(ReadRow{}, 42) == 42);
int main() { return by_name(ReadItem{}, 42); }
