/* cf-test
purpose = "The pure virtual member of an abstract class can be called through a concrete derived object."
clauses = ["class.abstract","class.virtual"]
mode = "run"
result = 42
*/
struct Shape { virtual int area() const = 0; };
struct Box final : Shape {
    int side;
    explicit Box(int n) : side(n) {}
    int area() const override { return side * 6; }
};
int measure(const Shape& shape) { return shape.area(); }
int main() { Box b(7); return measure(b); }
