/* cf-test
purpose = "Run a member function on a reference wrapper and a decayed copy."
clauses = ["thread.thread.constr", "func.invoke"]
mode = "run"
result = 42
hosted = true
*/
#include <thread>

#include <functional>
struct Object {
  int n = 0;
  int add(int a, int b) { return n += a + b; }
};
int main() {
  Object obj;
  std::thread copy(&Object::add, obj, 12, 30);
  copy.join();
  if (obj.n)
    return 1;
  std::thread ref(&Object::add, std::ref(obj), 29, 13);
  ref.join();
  return obj.n;
}
