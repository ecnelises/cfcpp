/* cf-test
purpose = "Round-trip virtual methods, pure virtual abstract bases, final/override specifiers, dynamic_cast, and typeid across semantic module interfaces."
clauses = ["module.interface", "class.virtual"]
mode = "run"
result = 42
units = ["units/semantic_virtual.cppm"]
*/
#include <typeinfo>
import semantic_virtual;

struct Square : Shape {
  int s;
  Square(int n) : s(n) {}
  int area() const override { return s * s; }
};

int main() {
  Rect r(4, 5);
  Square sq(4);
  const Shape &rr = r;
  const Shape &sr = sq;
  if (rr.area() != 20 || rr.kind() != 2)
    return 1;
  if (sr.area() != 16 || sr.kind() != 1)
    return 2;
  if (eval_shape(rr) != 22 || eval_shape(sr) != 17)
    return 3;
  if (!dynamic_cast<const Rect *>(&rr))
    return 4;
  if (dynamic_cast<const Rect *>(&sr) != nullptr)
    return 5;
  if (typeid(rr) != typeid(Rect) || typeid(sr) == typeid(Rect))
    return 6;
  return eval_shape(rr) + eval_shape(sr) + 3;
}
