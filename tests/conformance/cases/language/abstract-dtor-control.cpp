/* cf-test
purpose = "An abstract class with a non-virtual destructor excludes the virtual base but its concrete derived class includes it."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
struct Payload {
  ~Payload() noexcept(false) {}
};
struct Abstract : virtual Payload {
  virtual void f() = 0;
};
Abstract &ref() noexcept;
static_assert(noexcept(ref().~Abstract()));
struct D : Abstract {
  void f() override {}
};
D &obj() noexcept;
static_assert(!noexcept(obj().~D()));
int main() {
  D d;
  return 42;
}
