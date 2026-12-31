/* cf-test
purpose = "Compare two distinct abbreviated argument lists."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class U> int pick(Box<T, U>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
