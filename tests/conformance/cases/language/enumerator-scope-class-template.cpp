/* cf-test
purpose = "Resolve an injected class name in an instantiated enumerator definition."
clauses = ["basic.lookup.qual", "temp.dep.type"]
mode = "run"
result = 42
*/
template<class T> struct S {
  enum E : int { A = sizeof(T), B = S::A + 38 };
};
int main() { return S<int>::B; }
