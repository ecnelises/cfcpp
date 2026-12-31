/* cf-test
purpose = "Substitute a compound argument in place of the first default."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct Wrap {};
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class U, class V> int pick(Box<T, U, V>) { return 1; }
template<class T> int pick(Box<T, Wrap<T>>) { return 42; }
int main() { return pick(Box<int, Wrap<int>>{}); }
