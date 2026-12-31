/* cf-test
purpose = "Bind the initializer to a private constant through an aliased owner."
clauses = ["temp.spec", "class.access"]
mode = "run"
result = 42
*/
struct S {
private:
  static constexpr int i = 42;

public:
  template<class T> static constexpr int n = 1;
};
using A = S;
template<class T> constexpr int A::n<T *> = i;
int main() { return A::n<int *>; }
