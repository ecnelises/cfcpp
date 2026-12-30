/* cf-test
purpose = "Instantiate an inline static member variable template."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static inline T v = 42;
};
template int X::v<int>;
int main() { return X::v<int>; }
