/* cf-test
purpose = "Reject an inaccessible destructor of a direct virtual base."
clauses = ["class.dtor", "class.mi"]
mode = "diagnose"
code = "E.member.access"
*/
struct V {
private:
  ~V() {}
};
struct Arm : virtual V {
  ~Arm() {} // cf-fail
};
