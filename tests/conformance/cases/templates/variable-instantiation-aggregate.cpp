/* cf-test
purpose = "Instantiate an aggregate variable with direct-list initialization."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
template<class T> T v{42};
template S v<S>;
int main() { return v<S>.n; }
