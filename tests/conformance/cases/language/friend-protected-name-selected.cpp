/* cf-test
purpose = "Preserve the selected specialization for an independent qualifier."
clauses = ["class.friend", "temp.friend"]
mode = "run"
result = 42
*/
template<class> struct F;
struct A {
protected:
  using I = int;
};
struct B : A {
  friend struct F<int>;
};
template<class T> struct F {
  using X = B::I;
  static X read() { return 42; }
};
int main() { return F<int>::read(); }
