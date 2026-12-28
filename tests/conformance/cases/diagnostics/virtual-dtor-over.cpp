/* cf-test
purpose = "Reject a looser exception specification on a virtual base destructor override."
clauses = ["class.dtor", "class.mi", "class.virtual"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct V {
  virtual ~V() noexcept {}
};
struct Arm : virtual V {
  ~Arm() noexcept(false) override {} // cf-fail
};
