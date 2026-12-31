/* cf-test
purpose = "Substitute a concrete second argument into a dependent third parameter."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class U, class V> int pick(Box<T, U, V>) { return 1; }
template<class T> int pick(Box<T, int>) { return 42; }
int main() { return pick(Box<int>{}); }
