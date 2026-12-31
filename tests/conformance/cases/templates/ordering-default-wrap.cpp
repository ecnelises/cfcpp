/* cf-test
purpose = "Follow two levels of wrapper defaults."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct Wrap {};
template<class T, class U = Wrap<T>, class V = Wrap<U>> struct Box {};
template<class T, class U, class V> int pick(Box<T, U, V>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
