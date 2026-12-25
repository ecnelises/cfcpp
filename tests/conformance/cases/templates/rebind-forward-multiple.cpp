/* cf-test
purpose = "Multiple specializations of one forward declaration preserve the bound arguments and order."
clauses = ["temp.inst", "temp.over.link"]
mode = "run"
result = 42
*/
template<int N, class T> int value(T);
int one() { return value<40>(0L); }
int two() { return value<2>(0); }
template<int K, class U> int value(U u) { return K + u; }
int main() { return one() + two(); }
