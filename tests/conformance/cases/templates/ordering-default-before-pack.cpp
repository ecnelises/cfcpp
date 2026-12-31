/* cf-test
purpose = "Complete a default before an empty trailing pack."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class A, class B = A, class... C> struct Box {};
template<class T, class U, class... V> int pick(Box<T, U, V...>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
