/* cf-test
purpose = "Complete a nested class named through a written template-id."
clauses = ["class.qual", "temp.mem.class"]
mode = "run"
result = 42
*/
int g;
template<class T> struct O {
  struct R {
    int n;
    R(T i) : n(i) {}
  };
};
template<> O<int>::R::R(int i) : n(i + 1) {}
int main() { return O<int>::R{41}.n; }
