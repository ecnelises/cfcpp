/* cf-test
purpose = "Follow the member extern declaration with an instantiation definition."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static inline T v = 42;
};
extern template int X::v<int>;
template int X::v<int>;
int main() { return X::v<int>; }
