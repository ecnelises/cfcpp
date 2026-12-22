/* cf-test
purpose = "Implicit class instantiation does not require the definition of an unused non-virtual member function."
clauses = ["temp.inst"]
mode = "constexpr"
*/
template<class T> struct Item {
    constexpr int value() const { return 42; }
    int only_for_classes() const { return T::missing; }
};
static_assert(Item<int>{}.value() == 42);
