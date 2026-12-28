/* cf-test
purpose = "An implicit virtual destructor accounts for the throwing destructor of a virtual base even in an abstract class."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Payload {
  virtual ~Payload() noexcept(false) {}
};
struct Abstract : virtual Payload {
  virtual void f() = 0;
};
Abstract &ref() noexcept;
static_assert(!noexcept(ref().~Abstract()));
struct Final : Abstract {
  void f() override {}
  ~Final() noexcept(false) override {}
};
int main() {
  Final x;
  return 42;
}
