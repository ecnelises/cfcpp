/* cf-test
purpose = "Use a default declared before the definition with renamed parameters."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class> struct W {};
template<class A, class B = W<A>> struct Box;
template<class X, class Y> struct Box {};
template<class X, class Y> int pick(Box<X, Y>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
