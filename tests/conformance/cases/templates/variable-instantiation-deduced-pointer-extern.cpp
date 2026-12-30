/* cf-test
purpose = "Complete a deduced pointer after an extern declaration."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
int x = 42;
template<class T> auto *v = &x;
extern template int *v<int>;
template int *v<int>;
int main() { return *v<int>; }
