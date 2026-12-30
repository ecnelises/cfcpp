/* cf-test
purpose = "Preserve an enumerator at the upper bound of its 64-bit underlying type."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
enum class E : unsigned long long { v = 18446744073709551615ULL };
template<class T> int f() {
  return (unsigned long long)T::v == 18446744073709551615ULL ? 42 : 0;
}
int main() { return f<E>(); }
