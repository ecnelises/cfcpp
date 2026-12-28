/* cf-test
purpose = "A newly virtual destructor accounts for an indirect virtual base of an abstract parent."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Payload {
  ~Payload() noexcept(false) {}
};
struct Hidden : virtual Payload {
  virtual void f() = 0;
};
struct Interface : Hidden {
  virtual ~Interface() {}
};
Interface &ref() noexcept;
static_assert(!noexcept(ref().~Interface()));
struct D : Interface {
  void f() override {}
};
int main() {
  D x;
  return 42;
}
