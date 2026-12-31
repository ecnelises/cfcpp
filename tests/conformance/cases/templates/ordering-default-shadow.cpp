/* cf-test
purpose = "Match parameter positions when the primary and the overload use the same names in different orders."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class A, class B = A, class C = B *> struct Box {};
template<class B, class A, class C> int pick(Box<B, A, C>) { return 1; }
template<class B> int pick(Box<B>) { return 42; }
int main() { return pick(Box<int>{}); }
