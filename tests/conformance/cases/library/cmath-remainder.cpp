/* cf-test
purpose = "Use even quotient ties and a quotient exceeding binary64 range."
clauses = ["cmath.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cmath>
int main() {
  int quo = 0;
  if (std::remquo(7., -2., &quo) != -1 || quo != -4)
    return 1;
  if (std::remainder(5., 2.) != 1 || std::remainder(-7., 2.) != 1)
    return 2;
  if (!std::signbit(std::fmod(-6., 2.)) || std::fmod(3., 4.) != 3)
    return 3;
  if (std::remainder(3.f, 4.f) != -1 || std::fmod(0x1p1023, 0x1.8p-1021) != 0x1p-1021)
    return 4;
  return 42;
}
