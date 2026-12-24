/* cf-test
purpose = "Delay virtual bodies instantiated through a dependent base"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "run"
result = 42
*/
template <class T> struct Root {
  virtual int get() { return T::answer; }
};
struct Outer : Root<Outer> {
  static constexpr int answer = 42;
};
int main() {
  Outer a;
  Root<Outer> &r = a;
  return r.get();
}
