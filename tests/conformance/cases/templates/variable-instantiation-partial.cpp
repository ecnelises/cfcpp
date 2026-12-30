/* cf-test
purpose = "Instantiate a matching partial specialization."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> int v = 0;
template<class U> int v<U *> = 42;
template int v<long *>;
int main() { return v<long *>; }
