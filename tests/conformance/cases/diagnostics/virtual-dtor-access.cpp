/* cf-test
purpose = "Check virtual base cleanup in a separately defined derived destructor."
clauses = ["class.dtor", "class.mi"]
mode = "diagnose"
code = "E.member.access"
*/
struct V {
  friend struct Arm;

private:
  ~V() {}
};
struct Arm : virtual V {
  ~Arm() {}
};
struct D : Arm {
  ~D();
};
D::~D() {} // cf-fail
