/* cf-test
purpose = "A trailing type pack can be deduced from the actual arguments of a class specialization."
clauses = ["temp.deduct.type","temp.variadic"]
mode = "constexpr"
*/
template<class... T> struct Types {};
template<class... U> constexpr int count(Types<U...>) { return sizeof...(U); }
static_assert(count(Types<>{}) == 0);
static_assert(count(Types<int, short, double>{}) == 3);
