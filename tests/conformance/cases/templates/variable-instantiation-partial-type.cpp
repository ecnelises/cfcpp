/* cf-test
purpose = "Compare the requested type to the chosen partial specialization."
clauses = ["temp.explicit"]
mode = "run"
result = 42
*/
template<class T> T v = {};
template<class T> long v<T *> = 42;
template long v<int *>;
int main() { return v<int *>; }
