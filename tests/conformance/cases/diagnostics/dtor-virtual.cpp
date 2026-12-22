/* cf-test
purpose = "An overriding destructor cannot loosen the exception specification of its base."
clauses = ["class.dtor","except.spec"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct Base {
  virtual ~Base() = default;
};
struct Derived : Base {
  ~Derived() noexcept(false) {} // cf-fail
};
