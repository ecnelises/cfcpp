/* cf-test
purpose = "Specialize a member operator template of a non-template class."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
struct X {
  template<class T> int operator()(T) { return 1; }
};
template<> int X::operator()<int>(int) { return 42; }
int main() { return X{}(1); }
