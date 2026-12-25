/* cf-test
purpose = "Replacing the primary definition must not instantiate its invalid body"
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int get(T) { return T::missing; }
template<> int get<int>(int value) { return value; }
int main() { return get(42); }
