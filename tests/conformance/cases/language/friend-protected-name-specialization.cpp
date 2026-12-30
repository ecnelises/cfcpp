/* cf-test
purpose = "Grant access to the specified class template specialization."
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
  friend struct F<B>;
};
template<class T> struct F {
  using X = typename T::I;
  static X f() { return 42; }
};
int main() { return F<B>::f(); }
