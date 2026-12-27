/* cf-test
purpose = "An explicit instantiation can name a member function template of an ordinary class."
clauses = ["temp.explicit", "temp.deduct.decl"]
mode = "run"
result = 42
*/
struct Accumulator {
  int base;
  template<class T> int add(T n) { return base + n; }
};
template int Accumulator::add<int>(int);
int main() {
  Accumulator a{40};
  return a.add(2);
}
