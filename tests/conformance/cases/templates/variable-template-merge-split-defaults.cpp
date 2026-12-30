/* cf-test
purpose = "Combine dependent trailing and leading defaults from separate declarations."
clauses = ["temp.param"]
mode = "run"
result = 42
*/
template<class T, class U = T> extern U v;
template<class V = int, class W> W v = 42;
int main() { return v<>; }
