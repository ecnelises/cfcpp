/* cf-test
purpose = "Keep a separate specialization outside the grant."
clauses = ["class.friend", "temp.friend"]
mode = "diagnose"
code = "E.member.access"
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
  using X = typename T::I; // cf-fail
  static X f() { return 42; }
};
int main() { return F<A>::f(); }
