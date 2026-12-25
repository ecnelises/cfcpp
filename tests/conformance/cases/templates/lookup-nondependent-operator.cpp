/* cf-test
purpose = "An operator on two non-dependent arguments uses definition-time ADL"
clauses = ["temp.res", "over.match.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {};
template<class T> constexpr int operator+(Box<T>, Box<T>) { return 42; }
template<class T> int f(T, Box<Box<int>> a) { return a + a; }
template<class T> int operator+(Box<Box<T>>, Box<Box<T>>) { return 0; }
int main() { return f(0, Box<Box<int>>{}); }
