/* cf-test
purpose = "Select an explicit variable specialization ahead of a partial specialization."
clauses = ["temp.expl.spec", "temp.type", "temp.arg.nontype"]
mode = "run"
result = 42
*/
template<class T, auto N> constexpr int value = 1;
template<class T> constexpr int value<T *, 1> = 2;
template<> constexpr int value<int *, 1> = 40;
int main() { return value<int *, 1> + value<char *, 1>; }
