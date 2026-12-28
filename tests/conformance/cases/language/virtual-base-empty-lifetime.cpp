/* cf-test
purpose = "Construct and destroy an empty virtual base exactly once for each array element, retaining its identity through both arms."
clauses = ["class.mi", "class.base.init", "class.dtor"]
mode = "run"
result = 42
*/
int made, destroyed;
struct Empty;
Empty *seen[2];
struct Empty {
  Empty() { seen[made++] = this; }
  ~Empty() {
    if (this == seen[1 - destroyed])
      ++destroyed;
  }
};
struct Left : virtual Empty {
  int l = 13;
};
struct Right : virtual Empty {
  int r = 29;
};
struct Joined : Left, Right {};
Empty *from_left(Left *x) { return x; }
Empty *from_right(Right *x) { return x; }
int main() {
  int result = 0;
  {
    Joined values[2];
    if (made != 2 || destroyed || seen[0] == seen[1])
      return 1;
    if (from_left(values) != seen[0] || from_right(values) != seen[0])
      return 2;
    if (from_left(values + 1) != seen[1] || from_right(values + 1) != seen[1])
      return 3;
    result = values[0].l + values[1].r;
  }
  return destroyed == 2 ? result : 4;
}
