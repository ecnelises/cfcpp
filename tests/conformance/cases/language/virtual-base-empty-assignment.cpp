/* cf-test
purpose = "An implicit assignment through an arm passes the actual shared subobjects to the empty base assignment operator."
clauses = ["class.mi", "class.copy.assign"]
mode = "run"
result = 42
*/
struct Empty;
Empty *to;
const Empty *from;
struct Empty {
  Empty &operator=(const Empty &e) {
    to = this;
    from = &e;
    return *this;
  }
};
struct Root {
  int n;
};
struct Arm : virtual Empty, virtual Root {
  int a;
};
struct Reversed : virtual Root, Arm {
  int b;
};
void copy(Arm &a, const Arm &b) { a = b; }
int main() {
  Reversed x{}, y{};
  x.b = 21;
  y.n = 11;
  y.a = 10;
  y.b = 3;
  copy(x, y);
  if (to != static_cast<Empty *>(&x) || from != static_cast<Empty *>(&y))
    return 1;
  return x.n + x.a + x.b;
}
