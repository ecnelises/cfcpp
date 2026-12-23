/* cf-test
purpose = "Structural default arguments compare by the values of their subobjects."
clauses = ["temp.param", "temp.arg.nontype", "temp.expl.spec"]
mode = "run"
result = 42
*/
struct Point {
  int x;
  int y;
};
template <class T, Point P = Point{1, 2}> struct Box {
  int n = 0;
};
template <> struct Box<long> {
  int n = 42;
};
int main() {
  if (Box<long, Point{1, 3}>{}.n)
    return 1;
  return Box<long, Point{1, 2}>{}.n;
}
