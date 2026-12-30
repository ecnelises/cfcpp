/* cf-test
purpose = "Use a protected alias through a befriended class template."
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
  template<class> friend struct F;
};
template<class T> struct F {
  using X = typename T::I;
  static X f() { return 42; }
};
int main() { return F<B>::f(); }
