/* cf-test
purpose = "Use standard streams during static initialization and destruction."
clauses = ["ios.init","iostream.objects.overview"]
mode = "run"
result = 42
hosted = true
stdout = "start main stop"
*/
#include <cstdio>
#include <iostream>
#include <string>
struct Object {
  Object() { std::cout << "start "; }
  ~Object() { std::cout << " stop"; }
};
Object test;
int main() {
  std::cout << "main";
  return 42;
}
