/* cf-test
purpose = "A dereference in a decltype operand does not declare a function pointer."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
int value = 42;
template<int *p> int read(decltype(*p)) { return *p; }
int main() { return read<&value>(value); }
