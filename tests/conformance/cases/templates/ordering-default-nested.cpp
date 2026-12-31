/* cf-test
purpose = "Apply dependent defaults inside a wrapper."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T> struct Wrap {};
template<class T, class U = T, class V = U *> struct Box {};
template<class T, class U, class V> int pick(Wrap<Box<T, U, V>>) { return 1; }
template<class T> int pick(Wrap<Box<T>>) { return 42; }
int main() { return pick(Wrap<Box<int>>{}); }
