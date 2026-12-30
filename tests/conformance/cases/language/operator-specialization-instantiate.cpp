/* cf-test
purpose = "Instantiate a member operator explicitly using its complete declarator."
clauses = ["temp.expl.spec", "temp.explicit"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int operator*() { return 42; }
};
template int A<int>::operator*();
int main() { return *A<int>{}; }
