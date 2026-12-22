/* cf-test
purpose = "An explicit variant initializer suppresses the default on a different variant and does not construct inactive members."
clauses = ["class.union","class.base.init"]
mode = "constexpr"
*/
struct Item {
    int x;
    constexpr Item(int value) : x(value) {}
};
union Slot {
    int tag = 41;
    Item item;
    constexpr Slot() {}
    constexpr Slot(int x) : item(x) {}
    constexpr ~Slot() {}
};
static_assert(Slot{}.tag == 41);
static_assert(Slot{42}.item.x == 42);
union Alternate { int i; long l = 42; constexpr ~Alternate() {} };
static_assert(Alternate{}.l == 42);
