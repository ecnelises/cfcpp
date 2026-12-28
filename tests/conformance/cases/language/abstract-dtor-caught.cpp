/* cf-test
purpose = "Deleting through an abstract arm propagates an exception from the virtual base destructor."
clauses = ["except.spec", "class.dtor", "class.mi", "expr.delete"]
mode = "run"
result = 42
*/
struct Payload {
  ~Payload() noexcept(false) { throw 42; }
};
struct Abstract : virtual Payload {
  virtual void f() = 0;
  virtual ~Abstract() {}
};
struct D : Abstract {
  void f() override {}
};
int main() {
  Abstract *p = new D;
  try {
    delete p;
  } catch (int v) {
    return v;
  }
  return 1;
}
