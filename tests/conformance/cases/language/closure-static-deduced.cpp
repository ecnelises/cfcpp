/* cf-test
purpose = "Deduce a static member function template in the body of a closure."
clauses = ["expr.prim.lambda.capture", "temp.deduct.call"]
mode = "run"
result = 42
*/
struct C {
  template<class T> static constexpr int f(T t) { return t; }
  int g() {
    return [this] {
      constexpr auto x = f(42);
      return x;
    }();
  }
};
int main() { return C{}.g(); }
