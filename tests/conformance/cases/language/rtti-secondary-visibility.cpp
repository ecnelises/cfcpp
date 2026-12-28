/* cf-test
purpose = "Check ambiguous and inaccessible cross-casts, public downcasts through a repeated base, failed references, and complete-object recovery."
clauses = ["expr.dynamic.cast", "class.mi", "class.access.base", "expr.typeid"]
mode = "run"
result = 42
*/
#include <typeinfo>
struct Root { virtual int value() const { return 1; } };
struct A : Root { int value() const override { return 10; } };
struct B : Root { int value() const override { return 20; } };
struct Side { virtual int other() const { return 12; } };
struct Both : A, B, Side {};
struct Hidden : A, private B, Side {
  B *address() { return this; }
};
struct Missing : Side {};
int check(Root *a, Root *b, Side *s) {
  if (dynamic_cast<Root *>(s) != nullptr) return 1;
  if (dynamic_cast<A *>(b) != a || dynamic_cast<B *>(a) != b) return 2;
  auto p = dynamic_cast<Both *>(b);
  if (!p || dynamic_cast<Both *>(a) != p || dynamic_cast<void *>(s) != p) return 3;
  if (typeid(*b) != typeid(Both) || typeid(*b) != typeid(*s)) return 4;
  if (dynamic_cast<Missing *>(s)) return 5;
  try {
    (void)dynamic_cast<Missing &>(*s);
    return 6;
  } catch (const std::bad_cast &) {}
  return a->value() + b->value() + s->other();
}
int main() {
  Hidden h;
  Side *s = &h;
  B *b = h.address();
  if (dynamic_cast<B *>(s) || dynamic_cast<Hidden *>(b)) return 7;
  if (dynamic_cast<void *>(b) != &h || typeid(*b) != typeid(Hidden)) return 8;
  Both d;
  return check(static_cast<A *>(&d), static_cast<B *>(&d), &d);
}
