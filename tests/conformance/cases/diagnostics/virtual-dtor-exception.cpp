/* cf-test
purpose = "Validate the override exception specification even when another virtual base can throw."
clauses = ["class.dtor", "class.mi", "class.virtual"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct V {
  ~V() noexcept(false);
};
struct Base {
  virtual ~Base() noexcept {}
};
struct Arm : Base, virtual V {
  ~Arm() noexcept(false) override {} // cf-fail
};
