/* cf-test
purpose = "Friendship of an intermediate base cannot grant cleanup access to the most-derived class."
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
  ~D() {} // cf-fail
};
