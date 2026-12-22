/* cf-test
purpose = "Named structural template parameters expose their public data as constant expressions"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct Point {
  int x, y;
};
template <Point p> constexpr int sum() { return p.x + p.y; }
static_assert(sum<Point{20, 22}>() == 42);
int main() { return sum<Point{39, 3}>(); }
