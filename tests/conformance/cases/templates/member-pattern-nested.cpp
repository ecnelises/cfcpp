/* cf-test
purpose = "Define a member several classes below the primary template."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct A {
    struct S;
  };
};
template<class T> struct X<T>::A::S {
  T n;
};
int main() {
  X<int>::A::S s{42};
  return s.n;
}
