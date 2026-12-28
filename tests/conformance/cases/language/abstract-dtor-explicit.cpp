/* cf-test
purpose = "An explicit non-throwing destructor specification overrides the implicit result for a virtual base."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Payload {
  ~Payload() noexcept(false) {}
};
struct Abstract : virtual Payload {
  virtual void f() = 0;
  virtual ~Abstract() noexcept {}
};
struct D : Abstract {
  void f() override {}
  ~D() noexcept override {}
};
Abstract &ref() noexcept;
static_assert(noexcept(ref().~Abstract()));
int main() {
  D d;
  return 42;
}
