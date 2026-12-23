/* cf-test
purpose = "Yield polymorphic references without instantiating a stored abstract copy."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
struct A {
  virtual int f() = 0;
};
struct B : A {
  int f() override { return 42; }
};
std::generator<A &> g() {
  B b;
  co_yield b;
}
int main() {
  auto x = g();
  return (*x.begin()).f();
}
