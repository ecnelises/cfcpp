/* cf-test
purpose = "Diagnose ambiguous inherited deallocation at the array delete expression."
clauses = ["expr.delete", "class.member.lookup", "class.free"]
mode = "diagnose"
code = "E.class.ambiguous"
*/
struct A {
  static void operator delete[](void *);
};
struct B {
  static void operator delete[](void *);
};
struct Item : A, B {
  virtual ~Item() {}
};
void erase(Item *p) { delete[] p; } // cf-fail
