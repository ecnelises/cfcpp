/* cf-test
purpose = "Parse nested pointer and array declarators before selecting a pack."
clauses = ["temp.arg.explicit", "temp.variadic", "temp.deduct"]
mode = "run"
result = 42
*/
template<class... T> int pick() { return 40 + sizeof...(T); }
template<int... N> int pick() { return (N + ... + 0); }
int main() { return pick<int (*const)[4], int (**)[3]>(); }
