/* cf-test
purpose = "Resolve a variable template member of a class template specialization."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U> static inline U v = sizeof(T) + 38;
};
template int X<int>::v<int>;
int main() { return X<int>::v<int>; }
