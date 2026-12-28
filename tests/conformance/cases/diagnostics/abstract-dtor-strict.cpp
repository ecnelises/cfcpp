/* cf-test
purpose = "Reject a throwing implicit destructor that would override a non-throwing destructor in another base."
clauses = ["except.spec", "class.dtor", "class.mi", "class.virtual"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct Strict {
  virtual ~Strict() noexcept {}
};
struct Payload {
  ~Payload() noexcept(false) {}
};
struct Abstract : Strict, virtual Payload { // cf-fail
  virtual void f() = 0;
};
int main() { return 42; }
