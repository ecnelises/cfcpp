/* cf-test
purpose = "Match a pair of renamed parameters by position."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T, class U> struct X {
  struct S;
};
template<class B, class A> struct X<B, A>::S {
  B x;
  A y;
};
int main() {
  X<int, long>::S s{40, 2};
  return s.x + s.y;
}
