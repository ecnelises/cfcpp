/* cf-test
purpose = "Reject an ungranted specialization naming the same derived class."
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
  friend struct F<int>;
};
template<class T> struct F {
  using X = B::I; // cf-fail
  static X read() { return 42; }
};
int main() { return F<char>::read(); }
