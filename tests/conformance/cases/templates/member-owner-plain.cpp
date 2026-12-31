/* cf-test
purpose = "Keep a nested member pointer intact when decomposing the enclosing template-id."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
struct Base {
  int m;
};
template<class> struct Key {};
template<class M, class T> int choose(Key<M T::*>) { return 42; }
int main() { return choose(Key<int Base::*>{}); }
