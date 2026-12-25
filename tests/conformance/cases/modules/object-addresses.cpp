/* cf-test
purpose = "Import constant object addresses including members, inline pointers, a self-reference and the tail of an array."
clauses = ["module.reach", "expr.const", "basic.link"]
mode = "run"
result = 42
units = ["units/addresses.cppm"]
*/
import addresses;
static_assert(field == &points[1].x && *field == 3);
static_assert(item->y == 4);
static_assert(past == tail.last && past - tail.first == 2);
static_assert(tail.first[0] == 20);
static_assert(head.next == &head);
int main() {
  if (field != source() || &state != counter || &values[0] != &start) return 1;
  *counter += length;
  return current;
}
