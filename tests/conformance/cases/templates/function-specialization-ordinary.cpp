/* cf-test
purpose = "Keep a specialization distinct from an ordinary overload with identical parameter types"
clauses = ["temp.expl.spec", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int value(T) { return 0; }
template<> int value<int>(int) { return 40; }
int value(int) { return 2; }
int main() { return value<int>(0) + value(0); }
