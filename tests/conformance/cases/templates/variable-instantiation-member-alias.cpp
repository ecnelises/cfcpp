/* cf-test
purpose = "Resolve a member through a class alias."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static inline T v = 42;
};
using A = X;
template int A::v<int>;
int main() { return X::v<int>; }
