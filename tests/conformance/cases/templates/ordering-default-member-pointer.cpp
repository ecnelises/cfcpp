/* cf-test
purpose = "Preserve the owner in a pointer-to-member default."
clauses = ["temp.deduct.partial", "dcl.mptr"]
mode = "run"
result = 42
*/
template<class A, class B = int A::*> struct Box {};
struct S {};
template<class A, class B> int pick(Box<A, B>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<S>{}); }
