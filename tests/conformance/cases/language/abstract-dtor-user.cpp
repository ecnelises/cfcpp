/* cf-test
purpose = "A virtual destructor with a body and no exception specification reflects the destructor of its virtual base."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Payload {
  ~Payload() noexcept(false) {}
};
struct Abstract : virtual Payload {
  virtual void f() = 0;
  virtual ~Abstract() {}
};
struct D : Abstract {
  void f() override {}
  ~D() noexcept(false) override {}
};
Abstract &ref() noexcept;
static_assert(!noexcept(ref().~Abstract()));
int main() {
  D d;
  return 42;
}
