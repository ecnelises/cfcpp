/* cf-test
purpose = "Reject overriding the final destructor of a shared base."
clauses = ["class.dtor", "class.mi", "class.virtual"]
mode = "diagnose"
code = "E.virtual.final"
*/
struct V {
  virtual ~V() final {}
};
struct Arm : virtual V {
  ~Arm() override {} // cf-fail
};
