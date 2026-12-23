/* cf-test
purpose = "Check base destructor access in the derived constructor."
clauses = ["class.dtor","class.base.init"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  A(int) {}

private:
  ~A() {}
};
struct Owner : A {
  Owner() : A(42) {} // cf-fail
};
