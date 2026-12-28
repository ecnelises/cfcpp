/* cf-test
purpose = "Use a qualified enumerator as a constant argument."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
enum E { a = 42 };
template<int... V> int pick() { return (V + ... + 0); }
template<class... U> int pick() { return 11; }
int main() { return pick<E::a>(); }
