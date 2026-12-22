export module example.math;
int factor(int x) { return x * 6; }
export {
  constexpr int twice(int n) { return n * 2; }
  int scale(int);
  int data = 7;
  using Word = long;
}
export namespace arithmetic {
constexpr int offset = 2;
int plus(int n) { return offset + n; }
} // namespace arithmetic
export template <class T> T multiply(T x) { return factor(x); }
