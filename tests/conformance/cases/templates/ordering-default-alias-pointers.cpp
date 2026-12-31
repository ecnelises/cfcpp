/* cf-test
purpose = "Expand a pointer alias in successive default arguments."
clauses = ["temp.deduct.partial", "temp.alias"]
mode = "run"
result = 42
*/
template<class T> using Ptr = T *;
template<class T, class U = Ptr<T>, class V = Ptr<U>> struct Box {};
template<class T, class U, class V> int pick(Box<T, U, V>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
