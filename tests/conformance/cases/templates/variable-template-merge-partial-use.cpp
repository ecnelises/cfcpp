/* cf-test
purpose = "Complete an already used pointer partial when its definition appears."
clauses = ["temp.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int v = 0;
template<class T> extern int v<T *>;
int check() { return v<int *>; }
template<class U> int v<U *> = 42;
int main() { return check(); }
