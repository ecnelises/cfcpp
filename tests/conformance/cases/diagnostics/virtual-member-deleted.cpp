/* cf-test
purpose = "Diagnose a deleted function after the enclosing declaration is complete"
clauses = ["temp.inst", "temp.point", "class.virtual"]
mode = "diagnose"
code = "E.overload.deleted"
*/
template <class T> struct Root {
  virtual int read() {
    return T::answer(); // cf-fail
  }
};
struct A {
  Root<A> r;
  static int answer() = delete;
};
int main() {
  A a;
  return a.r.read();
}
