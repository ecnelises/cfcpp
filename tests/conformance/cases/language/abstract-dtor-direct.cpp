/* cf-test
purpose = "A defaulted virtual destructor of an abstract class includes a non-virtual throwing destructor in shared storage."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Payload {
  ~Payload() noexcept(false) {}
};
struct Abstract : virtual Payload {
  virtual void f() = 0;
  virtual ~Abstract() = default;
};
Abstract &ref() noexcept;
static_assert(!noexcept(ref().~Abstract()));
struct D : Abstract {
  void f() override {}
};
int main() {
  D d;
  return 42;
}
