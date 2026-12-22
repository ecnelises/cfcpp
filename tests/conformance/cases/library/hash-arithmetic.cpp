/* cf-test
purpose = "An unqualified enum has a hash and positive and negative zero hash equally"
clauses = ["unord.hash","hash.requirements"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
enum class Color : short { red = -1 };
int main() {
  auto f = std::hash<double>{};
  return f(0.0) == f(-0.0) && std::hash<Color>{}(Color::red) ==
                                  std::hash<Color>{}(Color::red)
             ? 42
             : 1;
}
