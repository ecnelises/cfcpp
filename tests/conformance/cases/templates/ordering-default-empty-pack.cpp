/* cf-test
purpose = "Order short fixed patterns when the primary ends in a pack."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class A, class B = A, class... C> struct Box {};
template<class T, class U> int pick(Box<T, U>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
