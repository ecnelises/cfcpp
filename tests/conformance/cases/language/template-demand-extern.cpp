/* cf-test
purpose = "An extern declaration may name an incomplete class template specialization."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static_assert(sizeof(T) > 8);
};
extern X<int> outside;
int main() { return 42; }
