/* cf-test
purpose = "Check a deleted virtual base destructor when an abstract arm gains a concrete derived class."
clauses = ["class.dtor", "class.mi"]
mode = "diagnose"
code = "E.dtor.deleted"
*/
struct V {
  ~V() = delete;
};
struct Arm : virtual V {
  virtual void f() = 0;
  ~Arm() {}
};
struct D : Arm {
  void f() override {}
  ~D() {} // cf-fail
};
