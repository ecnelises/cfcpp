/* cf-test
purpose = "A failure in one alias argument does not poison a subsequent specialization with valid arguments"
clauses = ["temp.alias", "temp.deduct.type", "dcl.ref"]
mode = "run"
result = 42
*/
template<class A, class B> using Keep = A;
template<class T, class U> struct Match { static constexpr int n = 20; };
template<class T> struct Match<T, Keep<T*, T&>> {
  static constexpr int n = 22;
};
int main() { return Match<void, void*>::n + Match<int, int*>::n; }
