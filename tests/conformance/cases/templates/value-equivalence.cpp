/* cf-test
purpose = "Equivalent structural arguments in different templates name one parameter object"
clauses = ["temp.param","temp.arg.nontype","temp.type"]
mode = "run"
result = 42
*/
struct Point {
  int x, y;
};
template <Point p> const Point *first() { return &p; }
template <Point p> const Point *second() { return &p; }
int main() {
  auto a = first<Point{20, 22}>();
  auto b = second<Point{20, 22}>();
  return a == b && a != first<Point{21, 21}>() ? a->x + b->y : 0;
}
