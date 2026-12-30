/* cf-test
purpose = "Complete an opaque declaration before instantiating the qualified lookup."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum class C : unsigned;
template<class T> constexpr auto get() { return T::red; }
enum class C : unsigned { red = 42 };
int main() { return int(get<C>()); }
