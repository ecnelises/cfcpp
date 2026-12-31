/* cf-test
purpose = "Compare a dependent function pointer default with an independently deduced argument."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class A, class B = A (*)(A)> struct Box {};
template<class A, class B> int pick(Box<A, B>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
