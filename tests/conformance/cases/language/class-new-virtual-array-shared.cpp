/* cf-test
purpose = "Two unrelated deleting destructors can inherit one unused array deallocation declaration."
clauses = ["expr.delete", "class.free", "basic.def.odr"]
mode = "run"
result = 42
*/
struct Empty {
  static void operator delete[](void *);
};
struct A : Empty {
  virtual ~A() {}
};
struct B : Empty {
  virtual ~B() {}
};
int main() {
  delete new A;
  delete new B;
  return 42;
}
