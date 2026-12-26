/* cf-test
purpose = "An inherited final overrider sees a base subobject even when it returns this."
clauses = ["expr.add", "class.virtual", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {
  virtual constexpr const Base *self() const { return this; }
};
struct Item : Base {
  int data[8]{};
};
constexpr Item items[2]{};
constexpr const Base *first = items;
static_assert(first->self() == first);
constexpr auto invalid = first->self() + 2; // cf-fail
