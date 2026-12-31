/* cf-test
purpose = "Deduce an integer parameter from the member's declaring class."
clauses = ["temp.deduct.type"]
mode = "run"
result = 42
*/
template<int> struct D {
  int m;
};
template<int I> int choose(int D<I>::*) { return I + 40; }
int main() { return choose(&D<2>::m); }
