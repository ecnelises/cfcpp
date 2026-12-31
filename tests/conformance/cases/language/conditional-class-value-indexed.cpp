/* cf-test
purpose = "Copy the class value selected from a prvalue and a const indexed reference."
clauses = ["expr.cond", "class.conv.fct"]
mode = "run"
result = 42
*/
struct Size {
  unsigned long long n;
  Size(unsigned long long n, bool) : n(n) {}
  operator unsigned long long() const { return n; }
};
struct Layout {
  Size get() const { return Size(42, true); }
};
template<class T> struct View {
  const T *data;
  const T &operator[](int i) const { return data[i]; }
};
int f(bool v) {
  Size x(42, false);
  Layout l;
  View<Size> a{&x};
  Size b = v ? l.get() : a[0];
  return b;
}
int main() { return f(0) + f(1) - 42; }
