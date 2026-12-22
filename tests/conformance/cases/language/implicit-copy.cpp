/* cf-test
purpose = "User-provided converting constructors do not suppress the implicit copy constructor."
clauses = ["class.copy.ctor"]
mode = "constexpr"
*/
struct Point {
  int x, y;
  constexpr Point(int a, int b) : x(a), y(b) {}
};
constexpr Point a(19, 23);
constexpr Point b(a);
static_assert(b.x + b.y == 42);
