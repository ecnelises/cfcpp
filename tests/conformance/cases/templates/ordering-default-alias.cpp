/* cf-test
purpose = "Order an abbreviated alias against a complete primary template-id."
clauses = ["temp.deduct.partial", "temp.alias"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T> using Alias = Box<T>;
template<class T, class U, class V> int pick(Box<T, U, V>) { return 1; }
template<class T> int pick(Alias<T>) { return 42; }
int main() { return pick(Box<int>{}); }
