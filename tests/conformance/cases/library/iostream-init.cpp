/* cf-test
purpose = "Allow copying Init while continuing to use stdout and stderr."
clauses = ["ios.init","iostream.objects.overview"]
mode = "run"
result = 42
hosted = true
stdout = "xy"
stderr = "errlog"
*/
#include <cstdio>
#include <iostream>
#include <string>
int main() {
  {
    std::ios_base::Init a;
    std::ios_base::Init b = a;
    b = a;
    std::cout << 'x';
  }
  std::cerr << "err";
  std::clog << "log";
  std::cout << 'y';
  return 42;
}
