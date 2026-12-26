/* cf-test
purpose = "A covariant result converts to the declared base even at offset zero."
clauses = ["expr.add", "class.virtual", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {
  int i;
};
struct Item : Base {};
struct Provider {
  constexpr virtual const Base *get() const = 0;
};
struct Items : Provider {
  Item data[3]{};
  constexpr const Item *get() const override { return data; }
};
constexpr Items items{};
constexpr const Provider &p = items;
static_assert(p.get() == items.data);
constexpr auto invalid = p.get() + 2; // cf-fail
