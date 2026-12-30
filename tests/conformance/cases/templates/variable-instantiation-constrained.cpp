/* cf-test
purpose = "Check the primary constraint before instantiating the initializer."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T>
  requires(sizeof(T) > 1)
T v = 42;
template int v<int>;
int main() { return v<int>; }
