/* cf-test
purpose = "Respect the public section of a nested class."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  class S;
};
template<class U> class X<U>::S {
public:
  U n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
