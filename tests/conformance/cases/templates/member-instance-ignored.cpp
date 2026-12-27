/* cf-test
purpose = "An explicit instantiation has no effect after a reachable explicit specialization of the same member."
clauses = ["temp.explicit", "temp.expl.spec", "temp.spec"]
mode = "run"
result = 42
*/
template<class T> struct S {
  template<class U> int f(U) { return 1; }
};
template<> template<> int S<int>::f(int n) { return n + 1; }
template int S<int>::f(int);
int main() { return S<int>{}.f(41); }
