/* cf-test
purpose = "Reject destruction of a concrete class with a deleted virtual base destructor."
clauses = ["class.dtor", "class.mi"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct V {
  ~V() = delete;
};
struct Arm : virtual V {
  ~Arm() {} // cf-fail
};
