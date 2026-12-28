/* cf-test
purpose = "Preserve type lookup for a typedef and an indirect type."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
using Size = int;
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<Size, Size *>(); }
