/* cf-test
purpose = "The most-derived class remains abstract until the pure virtual requirement is met."
clauses = ["class.abstract"]
mode = "diagnose"
code = "E.class.abstract"
*/
struct V {
  virtual void f() = 0;
};
struct L : virtual V {};
struct R : virtual V {};
struct D : L, R {};
int main() { D d; } // cf-fail
