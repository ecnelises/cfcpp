/* cf-test
purpose = "Delay virtual bodies through several nested specializations"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
template <class T> struct Root {
  virtual int get() { return T::answer; }
};
template <class T> struct Other {
  Root<T> i;
};
template <class T> struct Outer {
  Other<Outer> o;
  static constexpr int answer = 42;
};
int main() {
  Outer<int> a;
  return a.o.i.get();
}
