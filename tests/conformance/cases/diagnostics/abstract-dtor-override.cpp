/* cf-test
purpose = "A tightened destructor cannot be overridden by a potentially throwing implicit destructor in an abstract derived class."
clauses = ["except.spec", "class.dtor", "class.mi", "class.virtual"]
mode = "diagnose"
code = "E.virtual.signature"
*/
struct Payload {
  ~Payload() noexcept(false) {}
};
struct Base : virtual Payload {
  virtual ~Base() noexcept {}
  virtual int f() = 0;
};
struct Next : Base { // cf-fail
  virtual int g() = 0;
};
int main() { return 42; }
