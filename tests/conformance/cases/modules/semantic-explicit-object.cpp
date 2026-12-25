/* cf-test
purpose = "Round-trip C++23 explicit object parameters on methods and member function pointers through semantic module interfaces."
clauses = ["module.interface", "dcl.fct"]
mode = "run"
result = 42
years = [23, 26]
units = ["units/semantic_explicit_object.cppm"]
*/
import semantic_explicit_object;

int main() {
  Counter c{4};
  c.add(3);
  int (*fn)(const Counter &, int) = &Counter::read;
  int r = fn(c, 3);
  int s = c.snapshot(2);
  int moved = Counter{13}.consume();
  return r + s + moved;
}
