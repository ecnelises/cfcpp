/* cf-test
purpose = "Preserve the additional restriction on the final argument after matching a repeated parameter."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class V> int pick(Box<T, T, V>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
