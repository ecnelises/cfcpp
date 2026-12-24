/* cf-test
purpose = "Defer several specializations that depend on the same enclosing class"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
template <class T> struct Left {
  virtual int get() { return sizeof(T); }
};
template <class T> struct Right {
  virtual int get() { return T::sample(); }
};
struct Pair {
  Left<Pair> left;
  Right<Pair> right;
  static int sample() { return 42; }
};
int main() {
  Pair a;
  return a.left.get() == sizeof(Pair) ? a.right.get() : 0;
}
