/* cf-test
purpose = "Renamed definitions choose the corresponding parameter pattern among member overloads."
clauses = ["temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  template<class U> int pick(U, T);
  template<class U> int pick(T, U);
};
template<class A> template<class B> int Box<A>::pick(A, B) { return 40; }
template<class A> template<class B> int Box<A>::pick(B, A) { return 2; }
int main() { Box<int> b; return b.pick(1, 2L) + b.pick(2L, 1); }
