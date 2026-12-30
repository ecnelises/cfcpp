/* cf-test
purpose = "Permit an extern declaration without any use in the program."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = 42;
extern template int v<int>;
int main() { return 42; }
