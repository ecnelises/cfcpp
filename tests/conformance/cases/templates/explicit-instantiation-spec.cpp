/* cf-test
purpose = "Instantiation of a previously explicitly specialized function has no effect"
clauses = ["temp.explicit", "temp.expl.spec"]
mode = "run"
result = 42
*/
template<class T> int value(T) { static_assert(sizeof(T) == 0); return 0; }
template<> int value(int n) {return n + 1;}
template int value(int);
int main() {return value(41);}
