/* cf-test
purpose = "Use a renamed outer type parameter inside the nested class."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class U> struct X<U>::S {
  U n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
