/* cf-test
purpose = "A definition with explicit arguments does not introduce a new overload"
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> int answer(T) { return 40; }
template int answer<char>(char);
int answer(char) { return 2; }
int main() {return answer('x') + answer<char>('x');}
